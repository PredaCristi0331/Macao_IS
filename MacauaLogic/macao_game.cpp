#include "macao_game.hpp"

#include <algorithm>
#include <utility>

#include "card_rules.hpp"
#include "penalty_rules.hpp"
#include "special_card_rules.hpp"
#include "bot_strategy.hpp"
#include"pch.h"

namespace macao {

    MacaoGame::MacaoGame() {
        deck_.shuffle();
    }

    void MacaoGame::startGame() {
        if (phase_ != GamePhase::WaitingToStart) {
            return;
        }

        for (int index = 0; index < 5; ++index) {
            if (const auto playerCard = drawCardFromDeck()) {
                playerHand_.add(*playerCard);
            }

            if (const auto botCard = drawCardFromDeck()) {
                botHand_.add(*botCard);
            }
        }

        if (const auto firstCard = drawCardFromDeck()) {
            discardPile_.place(*firstCard);
        }

        phase_ = GamePhase::PlayerTurn;
        notifyTurnChanged();
    }

    bool MacaoGame::playCard(int handCardIndex, std::optional<CardSuit> requestedSuit) {
        if (phase_ != GamePhase::PlayerTurn ||
            !playerHand_.contains(handCardIndex) ||
            discardPile_.empty()) {
            return false;
        }

        const Card card = playerHand_.at(handCardIndex);
        const Card topCard = discardPile_.top();

        if (card.rank == CardRank::Ace &&
            !requestedSuit.has_value()) {
            return false;
        }

        if (!CardRules::canPlay(
            card,
            topCard,
            penaltyCards_,
            requestedSuit_)) {
            return false;
        }

        playerHand_.removeAt(handCardIndex);
        discardPile_.place(card);

        if (card.rank == CardRank::Ace) {
            requestedSuit_ = requestedSuit;
        }
        else {
            requestedSuit_.reset();
        }

        penaltyCards_ =
            PenaltyRules::addPenalty(penaltyCards_, card);

        if (penaltyCards_ > 0) {
            notifyPenalty();
        }

        skipNextTurn_ = SpecialCardRules::isSkipCard(card);

        notifyCardPlayed(card, true);



        if (playerHand_.size() == 0) {
            notifyGameOver(true);
            phase_ = GamePhase::GameOver;
            return true;
        }

        if (playerHand_.size() == 1) {
            awaitingMacaoCall_ = true;
            playerCalledMacao_ = false;
            macaoCallRemaining_ = 1.0;
            return true;
        }



        finishHumanTurn();
        return true;
    }

    bool MacaoGame::drawCard() {
        if (awaitingMacaoCall_) {
            return false;
        }

        if (phase_ != GamePhase::PlayerTurn) {
            return false;
        }

        const int cardsToDraw = penaltyCards_ > 0
            ? penaltyCards_
            : 1;

        bool drewAtLeastOneCard = false;

        for (int index = 0; index < cardsToDraw; ++index) {
            const auto card = drawCardFromDeck();

            if (!card.has_value()) {
                break;
            }

            playerHand_.add(*card);
            drewAtLeastOneCard = true;
            notifyCardDrawn(true);
        }

        if (!drewAtLeastOneCard) {
            return false;
        }

        if (penaltyCards_ > 0) {
            penaltyCards_ = 0;
            notifyPenalty();
        }

        finishHumanTurn();
        return true;
    }

    bool MacaoGame::callMacao() {
        if (phase_ != GamePhase::PlayerTurn ||
            !awaitingMacaoCall_ ||
            playerHand_.size() != 1) {
            return false;
        }

        playerCalledMacao_ = true;
        awaitingMacaoCall_ = false;
        macaoCallRemaining_ = 0.0;

        for (IMacaoObserver* observer : observers_) {
            if (observer != nullptr) {
                observer->onMacaoCalled(true, true);
            }
        }

        continueAfterMacaoCall();
        return true;
    }

    void MacaoGame::finishHumanTurn() {
        if (skipNextTurn_) {
            skipNextTurn_ = false;
            phase_ = GamePhase::PlayerTurn;
            notifyTurnChanged();
            return;
        }

        phase_ = GamePhase::BotTurn;
        botTurnDelayRemaining_ = 1.5;
        notifyTurnChanged();
    }

    void MacaoGame::executeBotTurn() {
        phase_ = GamePhase::BotTurn;

        while (phase_ == GamePhase::BotTurn) {
            const bool playedCard = playBotCard();

            if (playedCard && botHand_.size() == 0) {
                phase_ = GamePhase::GameOver;
                notifyGameOver(false);
                return;
            }

            if (!playedCard) {
                const int cardsToDraw = penaltyCards_ > 0
                    ? penaltyCards_
                    : 1;

                for (int index = 0; index < cardsToDraw; ++index) {
                    if (const auto card = drawCardFromDeck()) {
                        botHand_.add(*card);
                        notifyCardDrawn(false);
                    }
                    else {
                        break;
                    }
                }

                if (penaltyCards_ > 0) {
                    penaltyCards_ = 0;
                    notifyPenalty();
                }

                phase_ = GamePhase::PlayerTurn;
                notifyTurnChanged();
                return;
            }

            if (skipNextTurn_) {
                skipNextTurn_ = false;
                notifyTurnChanged();
                continue;
            }

            phase_ = GamePhase::PlayerTurn;
            notifyTurnChanged();
        }
    }

    bool MacaoGame::playBotCard() {
        if (discardPile_.empty()) {
            return false;
        }

        const int cardIndex = BotStrategy::chooseCardIndex(
            botHand_,
            discardPile_.top(),
            penaltyCards_
        );

        if (cardIndex < 0) {
            return false;
        }

        const Card card = botHand_.at(cardIndex);

        botHand_.removeAt(cardIndex);
        discardPile_.place(card);

        penaltyCards_ =
            PenaltyRules::addPenalty(
                penaltyCards_,
                card
            );
        skipNextTurn_ = SpecialCardRules::isSkipCard(card);
        if (penaltyCards_ > 0) {
            notifyPenalty();
        }

        notifyCardPlayed(card, false);
        return true;
    }

    void MacaoGame::addObserver(IMacaoObserver& observer) {
        if (std::find(
            observers_.begin(),
            observers_.end(),
            &observer
        ) == observers_.end()) {
            observers_.push_back(&observer);
        }
    }

    void MacaoGame::removeObserver(IMacaoObserver& observer) {
        observers_.erase(
            std::remove(
                observers_.begin(),
                observers_.end(),
                &observer
            ),
            observers_.end()
        );
    }

    void MacaoGame::notifyCardPlayed(
        const Card& card,
        bool byHuman
    ) {
        for (IMacaoObserver* observer : observers_) {
            if (observer != nullptr) {
                observer->onCardPlayed(card, byHuman);
            }
        }
    }

    void MacaoGame::notifyCardDrawn(bool byHuman) {
        for (IMacaoObserver* observer : observers_) {
            if (observer != nullptr) {
                observer->onCardDrawn(byHuman);
            }
        }
    }

    void MacaoGame::notifyTurnChanged() {
        for (IMacaoObserver* observer : observers_) {
            if (observer != nullptr) {
                observer->onTurnChanged(phase_);
            }
        }
    }

    void MacaoGame::notifyPenalty() {
        for (IMacaoObserver* observer : observers_) {
            if (observer != nullptr) {
                observer->onPenaltyAccumulated(penaltyCards_);
            }
        }
    }

    void MacaoGame::notifyGameOver(bool humanWon) {
        for (IMacaoObserver* observer : observers_) {
            if (observer != nullptr) {
                observer->onGameOver(humanWon);
            }
        }
    }

    GamePhase MacaoGame::getPhase() const noexcept {
        return phase_;
    }

    Card MacaoGame::getTopDiscardCard() const noexcept {
        return discardPile_.top();
    }

    int MacaoGame::getPlayerCardCount() const noexcept {
        return playerHand_.size();
    }

    int MacaoGame::getBotCardCount() const noexcept {
        return botHand_.size();
    }

    int MacaoGame::getPenaltyCards() const noexcept {
        return penaltyCards_;
    }

    std::unique_ptr<IMacaoGame> createMacaoGame() {
        return std::make_unique<MacaoGame>();
    }

    std::optional<Card> MacaoGame::drawCardFromDeck() {
        if (deck_.empty()) {
            recycleDiscardPile();
        }

        return deck_.draw();
    }

    void MacaoGame::recycleDiscardPile() {
        std::vector<Card> recycledCards =
            discardPile_.takeAllExceptTop();

        deck_.addCards(std::move(recycledCards));
        deck_.shuffle();
    }

    void MacaoGame::continueAfterMacaoCall() {
        finishHumanTurn();
        
    }

    Card MacaoGame::getPlayerCard(int index) const {
        return playerHand_.at(index);
    }

    std::optional<CardSuit>
        MacaoGame::getRequestedSuit() const noexcept {
        return requestedSuit_;
    }

    void MacaoGame::update(double deltaSeconds) {
        if (deltaSeconds <= 0.0 ||
            phase_ == GamePhase::GameOver) {
            return;
        }

        if (awaitingMacaoCall_) {
            macaoCallRemaining_ -= deltaSeconds;

            if (macaoCallRemaining_ > 0.0) {
                return;
            }

            awaitingMacaoCall_ = false;
            macaoCallRemaining_ = 0.0;

            for (int index = 0; index < 5; ++index) {
                const auto card = drawCardFromDeck();
                if (!card.has_value()) {
                    break;
                }

                playerHand_.add(*card);
                notifyCardDrawn(true);
            }

            for (IMacaoObserver* observer : observers_) {
                if (observer != nullptr) {
                    observer->onMacaoCalled(false,  false);
                }
            }

            finishHumanTurn();
            return;
        }

        if (phase_ == GamePhase::BotTurn) {
            botTurnDelayRemaining_ -= deltaSeconds;

            if (botTurnDelayRemaining_ <= 0.0) {
                botTurnDelayRemaining_ = 0.0;
                executeBotTurn();
            }
        }
    }


} // namespace macao