#pragma once

#include "card.hpp"
#include "card_types.hpp"

namespace macao {

    class IMacaoObserver {
    public:
        virtual ~IMacaoObserver() = default;

        virtual void onCardPlayed(
            const Card& card,
            bool playedByHuman
        ) = 0;

        virtual void onCardDrawn(
            bool drawnByHuman
        ) = 0;

        virtual void onTurnChanged(
            GamePhase phase
        ) = 0;

        virtual void onPenaltyAccumulated(
            int cardsToDraw
        ) = 0;

        virtual void onMacaoCalled(
            bool byHuman,
            bool calledCorrectly
        ) = 0;

        virtual void onGameOver(
            bool humanWon
        ) = 0;
    };

} // namespace macao