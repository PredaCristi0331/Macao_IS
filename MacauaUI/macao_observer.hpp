
#pragma once

#include <string>

#include "imacao_observer.hpp"

namespace macao::ui {

    class MacaoObserver final : public macao::IMacaoObserver {
    public:
        void onCardPlayed(
            const macao::Card& card,
            bool playedByHuman
        ) override;

        void onCardDrawn(bool drawnByHuman) override;
        void onTurnChanged(macao::GamePhase phase) override;
        void onPenaltyAccumulated(int cardsToDraw) override;
        void onPlayerCalledMacao(bool calledCorrectly) override;
        void onGameOver(bool humanWon) override;

        const std::string& message() const noexcept;
        int penaltyCards() const noexcept;


    private:
        std::string message_;
        int penaltyCards_{ 0 };
    };

} // namespace macao::ui
