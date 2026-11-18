#pragma once

#include "card.hpp"

#include"pch.h"

namespace macao {

    class SpecialCardRules {
    public:
        static bool isPenaltyCard(const Card& card) noexcept;
        static bool isSkipCard(const Card& card) noexcept;
        static bool isSuitChangingCard(const Card& card) noexcept;

        static int penaltyValue(const Card& card) noexcept;
    };

} // namespace macao