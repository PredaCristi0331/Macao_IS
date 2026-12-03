#pragma once

#include <memory>
#include <optional>

#include "imacao_observer.hpp"
#include "card.hpp"
#include "card_types.hpp"

namespace macao {

    class IMacaoGame {
    public:
        virtual ~IMacaoGame() = default;

        virtual void addObserver(IMacaoObserver& observer) = 0;
        virtual void removeObserver(IMacaoObserver& observer) = 0;

        virtual void startGame() = 0;
        virtual bool playCard(
            int handCardIndex,
            std::optional<CardSuit> requestedSuit = std::nullopt
        ) = 0;
        virtual bool drawCard() = 0;
        virtual bool callMacao() = 0;

        virtual GamePhase getPhase() const noexcept = 0;
        virtual Card getTopDiscardCard() const noexcept = 0;
        virtual int getPlayerCardCount() const noexcept = 0;
        virtual int getBotCardCount() const noexcept = 0;
        virtual int getPenaltyCards() const noexcept = 0;
        virtual std::optional<CardSuit> getRequestedSuit() const noexcept = 0;
        virtual Card getPlayerCard(int index) const = 0;
        virtual void update(double deltaSeconds) = 0;
    };

    std::unique_ptr<IMacaoGame> createMacaoGame();

} // namespace macao