#pragma once

#include "card.hpp"


namespace macao {

    class PenaltyRules {
    public:
        static int addPenalty(
            int currentPenalty,
            const Card& playedCard
        ) noexcept;

        static bool canCounterPenalty(
            const Card& playedCard,
            int currentPenalty
        ) noexcept;

        static bool hasActivePenalty(
            int currentPenalty
        ) noexcept;
    };

} // namespace macao