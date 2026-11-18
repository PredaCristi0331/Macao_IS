#include "card_rules.hpp"

#include "penalty_rules.hpp"
#include"pch.h"

namespace macao {

    bool CardRules::canPlay(
        const Card& card,
        const Card& topCard,
        int activePenalty,
        std::optional<CardSuit> requestedSuit
    ) noexcept {
        if (!PenaltyRules::canCounterPenalty(
            card,
            activePenalty)) {
            return false;
        }

        if (requestedSuit.has_value() &&
            card.rank != CardRank::Ace &&
            card.suit != requestedSuit.value()) {
            return false;
        }

        if (card.rank == CardRank::Ace) {
            return true;
        }

        return card.suit == topCard.suit ||
            card.rank == topCard.rank;
    }

} // namespace macao