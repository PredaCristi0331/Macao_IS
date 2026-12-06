#include "macao_game.hpp"

#include <algorithm>
#include <utility>

#include "card_rules.hpp"
#include "penalty_rules.hpp"
#include "special_card_rules.hpp"
#include "bot_strategy.hpp"
#include "pch.h"

namespace macao {

    MacaoGame::MacaoGame() {
        deck_.shuffle();
    }

    void MacaoGame::startGame() {
        deck_ = Deck();
        deck_.shuffle();
        discardPile_ = DiscardPile();
        playerHand_ = Hand();
        botHand_ = Hand();

        penaltyCards_ = 0;
        pendingSkips_ = 0;
        remainingHumanSkips_ = 0;
        remainingBotSkips_ = 0;
        requestedSuit_.reset();
        awaitingMacaoCall_ = false;
        playerCalledMacao_ = false;
        macaoCallRemaining_ = 0.0;
        botTurnDelayRemaining_ = 0.0;

        for (IMacaoObserver* observer : observers_) {
            if (observer != nullptr) {
                observer->onPenaltyAccumulated(0);
                observer->onSkipAccumulated(0);
                observer->onSuitRequested(std::nullopt);
            }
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
        if (card.rank == CardRank::Ace && !requestedSuit.has_value()) {
            return false;
        }

        if (!CardRules::canPlay(
            card, discardPile_.top(), penaltyCards_, requestedSuit_, pendingSkips_)) {
            return false;
        }

        playerHand_.removeAt(handCardIndex);
        discardPile_.place(card);

        requestedSuit_ = (card.rank == CardRank::Ace) ? requestedSuit : std::nullopt;
        for (IMacaoObserver* observer : observers_) {
            if (observer != nullptr) {
                observer->onSuitRequested(requestedSuit_);
            }
        }

        penaltyCards_ = PenaltyRules::addPenalty(penaltyCards_, card);
        if (penaltyCards_ > 0) {
            notifyPenalty();
        }

        if (SpecialCardRules::isSkipCard(card)) {
            ++pendingSkips_;
            for (IMacaoObserver* observer : observers_) {
                if (observer != nullptr) {
                    observer->onSkipAccumulated(pendingSkips_);
                }
            }
        }

        notifyCardPlayed(card, true);

        if (playerHand_.size() == 0) {
            phase_ = GamePhase::GameOver;
            notifyGameOver(true);
            return true;
        }

        if (playerHand_.size() == 1) {
            awaitingMacaoCall_ = true;
            playerCalledMacao_ = false;
            macaoCallRemaining_ = 3.0;
            return true;
        }

        finishHumanTurn();
        return true;
    }

    bool MacaoGame::drawCard() {
        if (awaitingMacaoCall_ || phase_ != GamePhase::PlayerTurn) {
            return false;
        }

        if (pendingSkips_ > 0) {
            remainingHumanSkips_ = pendingSkips_;
            pendingSkips_ = 0;
            for (IMacaoObserver* observer : observers_) {
                if (observer != nullptr) {
                    observer->onSkipAccumulated(0);
                }
            }
            notifyTurnSkipped(true, remainingHumanSkips_);
            phase_ = GamePhase::BotTurn;
            botTurnDelayRemaining_ = 1.5;
            return true;
        }

        const int cardsToDraw = penaltyCards_ > 0 ? penaltyCards_ : 1;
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
        if (remainingBotSkips_ > 0) {
            --remainingBotSkips_;
            if (remainingBotSkips_ > 0) {
                notifyTurnSkipped(false, remainingBotSkips_);
                phase_ = GamePhase::PlayerTurn;
                return;
            }
        }

        phase_ = GamePhase::BotTurn;
        botTurnDelayRemaining_ = 1.5;
        notifyTurnChanged();
    }

    void MacaoGame::executeBotTurn() {
        phase_ = GamePhase::BotTurn;

        if (pendingSkips_ > 0) {
            if (playBotCard()) {
                if (botHand_.size() == 0) {
                    phase_ = GamePhase::GameOver;
                    notifyGameOver(false);
                    return;
                }
                phase_ = GamePhase::PlayerTurn;
                notifyTurnChanged();
                return;
            }

            remainingBotSkips_ = pendingSkips_;
            pendingSkips_ = 0;
            for (IMacaoObserver* observer : observers_) {
                if (observer != nullptr) {
                    observer->onSkipAccumulated(0);
                }
            }
            notifyTurnSkipped(false, remainingBotSkips_);
            phase_ = GamePhase::PlayerTurn;
            notifyTurnChanged();
            return;
        }

        if (playBotCard()) {
            if (botHand_.size() == 0) {
                phase_ = GamePhase::GameOver;
                notifyGameOver(false);
                return;
            }
        }
        else {
            const int cardsToDraw = penaltyCards_ > 0 ? penaltyCards_ : 1;
            for (int index = 0; index < cardsToDraw; ++index) {
                const auto card = drawCardFromDeck();
                if (!card.has_value()) {
                    break;
                }
                botHand_.add(*card);
                notifyCardDrawn(false);
            }

            if (penaltyCards_ > 0) {
                penaltyCards_ = 0;
                notifyPenalty();
            }
        }

        if (remainingHumanSkips_ > 0) {
            --remainingHumanSkips_;
            if (remainingHumanSkips_ > 0) {
                notifyTurnSkipped(true, remainingHumanSkips_);
                phase_ = GamePhase::BotTurn;
                botTurnDelayRemaining_ = 1.5;
                return;
            }
        }

        phase_ = GamePhase::PlayerTurn;
        notifyTurnChanged();
    }

    bool MacaoGame::playBotCard() {
        if (discardPile_.empty()) {
            return false;
        }

        const int cardIndex = BotStrategy::chooseCardIndex(
            botHand_, discardPile_.top(), penaltyCards_, requestedSuit_, pendingSkips_
        );
        if (cardIndex < 0) {
            return false;
        }

        const Card card = botHand_.at(cardIndex);
        botHand_.removeAt(cardIndex);
        discardPile_.place(card);

        requestedSuit_ = (card.rank == CardRank::Ace) ? std::optional<CardSuit>{card.suit} : std::nullopt;
        for (IMacaoObserver* observer : observers_) {
            if (observer != nullptr) {
                observer->onSuitRequested(requestedSuit_);
            }
        }

        penaltyCards_ = PenaltyRules::addPenalty(penaltyCards_, card);
        if (penaltyCards_ > 0) {
            notifyPenalty();
        }

        if (SpecialCardRules::isSkipCard(card)) {
            ++pendingSkips_;
            for (IMacaoObserver* observer : observers_) {
                if (observer != nullptr) {
                    observer->onSkipAccumulated(pendingSkips_);
                }
            }
        }

        notifyCardPlayed(card, false);
        return true;
    }

    void MacaoGame::addObserver(IMacaoObserver& observer) {
        if (std::find(observers_.begin(), observers_.end(), &observer) == observers_.end()) {
            observers_.push_back(&observer);
        }
    }

    void MacaoGame::removeObserver(IMacaoObserver& observer) {
        observers_.erase(
            std::remove(observers_.begin(), observers_.end(), &observer),
            observers_.end()
        );
    }

    void MacaoGame::notifyCardPlayed(const Card& card, bool byHuman) {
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

    void MacaoGame::notifyTurnSkipped(bool skippedHuman, int skippedTurns) {
        for (IMacaoObserver* observer : observers_) {
            if (observer != nullptr) {
                observer->onTurnSkipped(skippedHuman, skippedTurns);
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

    GamePhase MacaoGame::getPhase() const noexcept { return phase_; }
    Card MacaoGame::getTopDiscardCard() const noexcept { return discardPile_.top(); }
    int MacaoGame::getPlayerCardCount() const noexcept { return playerHand_.size(); }
    int MacaoGame::getBotCardCount() const noexcept { return botHand_.size(); }
    int MacaoGame::getPenaltyCards() const noexcept { return penaltyCards_; }
    Card MacaoGame::getPlayerCard(int index) const { return playerHand_.at(index); }
    std::optional<CardSuit> MacaoGame::getRequestedSuit() const noexcept { return requestedSuit_; }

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
        std::vector<Card> recycledCards = discardPile_.takeAllExceptTop();
        deck_.addCards(std::move(recycledCards));
        deck_.shuffle();
    }

    void MacaoGame::continueAfterMacaoCall() {
        finishHumanTurn();
    }

    void MacaoGame::update(double deltaSeconds) {
        if (deltaSeconds <= 0.0 || phase_ == GamePhase::GameOver) {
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
                    observer->onMacaoCalled(false, false);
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