#include "macao_game.hpp"

#include <algorithm>
#include <utility>

#include "card_rules.hpp"
#include "penalty_rules.hpp"
#include "special_card_rules.hpp"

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
            requestedSuit)) {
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

        notifyCardPlayed(card, true);

        if (playerHand_.size() == 0) {
            notifyGameOver(true);
            phase_ = GamePhase::GameOver;
            return true;
        }

        finishHumanTurn();
        return true;
    }

    bool MacaoGame::drawCard() {
        if (phase_ != GamePhase::PlayerTurn) {
            return false;
        }

        const int cardsToDraw = penaltyCards_ > 0
            ? penaltyCards_
            : 1;

        bool drewAtLeastOneCard = false;

        for (int index = 0; index < cardsToDraw; ++index) {
            const auto card = deck_.draw();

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

        penaltyCards_ = 0;
        finishHumanTurn();
        return true;
    }

    bool MacaoGame::callMacao() {
        if (phase_ != GamePhase::PlayerTurn ||
            playerHand_.size() != 1) {
            return false;
        }

        playerCalledMacao_ = true;

        for (IMacaoObserver* observer : observers_) {
            if (observer != nullptr) {
                observer->onPlayerCalledMacao(true);
            }
        }

        return true;
    }

    void MacaoGame::finishHumanTurn() {
        phase_ = GamePhase::BotTurn;
        notifyTurnChanged();
        executeBotTurn();
    }

    void MacaoGame::executeBotTurn() {
        if (playBotCard()) {
            if (botHand_.size() == 0) {
                notifyGameOver(false);
                phase_ = GamePhase::GameOver;
                return;
            }
        }
        else {
            const int cardsToDraw = penaltyCards_ > 0
                ? penaltyCards_
                : 1;

            for (int index = 0; index < cardsToDraw; ++index) {
                if (const auto card = deck_.draw()) {
                    botHand_.add(*card);
                    notifyCardDrawn(false);
                }
            }

            penaltyCards_ = 0;
        }

        phase_ = GamePhase::PlayerTurn;
        notifyTurnChanged();
    }

    bool MacaoGame::playBotCard() {
        if (discardPile_.empty()) {
            return false;
        }

        const Card topCard = discardPile_.top();

        for (int index = 0; index < botHand_.size(); ++index) {
            const Card card = botHand_.at(index);

            if (!CardRules::canPlay(
                card,
                topCard,
                penaltyCards_)) {
                continue;
            }

            botHand_.removeAt(index);
            discardPile_.place(card);

            penaltyCards_ =
                PenaltyRules::addPenalty(penaltyCards_, card);

            notifyCardPlayed(card, false);
            return true;
        }

        return false;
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

} // namespace macao