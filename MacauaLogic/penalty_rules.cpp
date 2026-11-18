#include "penalty_rules.hpp"

#include "special_card_rules.hpp"
#include"pch.h"

namespace macao {

    int PenaltyRules::addPenalty(
        int currentPenalty,
        const Card& playedCard
    ) noexcept {
        if (currentPenalty < 0) {
            currentPenalty = 0;
        }

        return currentPenalty +
            SpecialCardRules::penaltyValue(playedCard);
    }

    bool PenaltyRules::canCounterPenalty(
        const Card& playedCard,
        int currentPenalty
    ) noexcept {
        if (currentPenalty <= 0) {
            return true;
        }

        return SpecialCardRules::isPenaltyCard(playedCard);
    }

    bool PenaltyRules::hasActivePenalty(
        int currentPenalty
    ) noexcept {
        return currentPenalty > 0;
    }

} // namespace macao