#pragma once

#include <memory>

#include "card.hpp"
#include "card_types.hpp"
#include "imacao_observer.hpp"

namespace macao {

    class IMacaoGame {
    public:
        virtual ~IMacaoGame() = default;

        virtual void addObserver(IMacaoObserver& observer) = 0;
        virtual void removeObserver(IMacaoObserver& observer) = 0;

        virtual void startGame() = 0;
        virtual bool playCard(int handCardIndex) = 0;
        virtual bool drawCard() = 0;
        virtual bool callMacao() = 0;

        virtual GamePhase getPhase() const noexcept = 0;
        virtual Card getTopDiscardCard() const noexcept = 0;
        virtual int getPlayerCardCount() const noexcept = 0;
        virtual int getBotCardCount() const noexcept = 0;
        virtual int getPenaltyCards() const noexcept = 0;
    };

    std::unique_ptr<IMacaoGame> createMacaoGame();

} // namespace macao