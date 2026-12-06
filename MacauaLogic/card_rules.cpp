// card_rules.cpp
#include "pch.h"
#include "card_rules.hpp"

#include "penalty_rules.hpp"
#include "special_card_rules.hpp"

namespace macao {

    bool CardRules::canPlay(
        const Card& card,
        const Card& topCard,
        int activePenalty,
        std::optional<CardSuit> requestedSuit,
        int pendingSkips
    ) noexcept {
        if (!PenaltyRules::canCounterPenalty(card, activePenalty)) {
            return false;
        }

        if (pendingSkips > 0) {
            return SpecialCardRules::isSkipCard(card);
        }

        if (card.rank == CardRank::Ace) {
            return true;
        }

        if (requestedSuit.has_value()) {
            return card.suit == requestedSuit.value();
        }

        return card.suit == topCard.suit ||
            card.rank == topCard.rank;
    }

} // namespace macao