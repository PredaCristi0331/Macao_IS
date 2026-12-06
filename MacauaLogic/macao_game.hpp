#pragma once

#include <memory>
#include <vector>
#include <optional>
#include "imacao_game.hpp"
#include "deck.hpp"
#include "discard_pile.hpp"
#include "hand.hpp"
#include "pch.h"

namespace macao {

    class MacaoGame final : public IMacaoGame {
    public:
        MacaoGame();

        void addObserver(IMacaoObserver& observer) override;
        void removeObserver(IMacaoObserver& observer) override;

        void startGame() override;
        bool playCard(
            int handCardIndex,
            std::optional<CardSuit> requestedSuit
        ) override;

        std::optional<CardSuit> getRequestedSuit() const noexcept override;
        bool drawCard() override;
        bool callMacao() override;

        GamePhase getPhase() const noexcept override;
        Card getTopDiscardCard() const noexcept override;
        int getPlayerCardCount() const noexcept override;
        int getBotCardCount() const noexcept override;
        int getPenaltyCards() const noexcept override;
        Card getPlayerCard(int index) const override;
        void update(double deltaSeconds) override;

    private:
        void notifyCardPlayed(const Card& card, bool byHuman);
        void notifyCardDrawn(bool byHuman);
        void notifyTurnChanged();
        void notifyTurnSkipped(bool skippedHuman, int skippedTurns);
        void notifyPenalty();
        void notifyGameOver(bool humanWon);

        void executeBotTurn();
        bool playBotCard();
        void finishHumanTurn();
        std::optional<Card> drawCardFromDeck();
        void recycleDiscardPile();
        void continueAfterMacaoCall();

        Deck deck_;
        DiscardPile discardPile_;
        Hand playerHand_;
        Hand botHand_;

        GamePhase phase_{ GamePhase::WaitingToStart };
        int penaltyCards_{ 0 };
        int pendingSkips_{ 0 };
        int remainingHumanSkips_{ 0 };
        int remainingBotSkips_{ 0 };
        bool playerCalledMacao_{ false };
        std::optional<CardSuit> requestedSuit_;
        std::vector<IMacaoObserver*> observers_;
        bool awaitingMacaoCall_{ false };
        double botTurnDelayRemaining_{ 0.0 };
        double macaoCallRemaining_{ 0.0 };
    };

    std::unique_ptr<IMacaoGame> createMacaoGame();

} // namespace macao