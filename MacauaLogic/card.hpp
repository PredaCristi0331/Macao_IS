#pragma once

#include "card_types.hpp"

namespace macao {

    struct Card {
        CardSuit suit;
        CardRank rank;

        constexpr bool operator==(const Card&) const = default;
    };

} // namespace macao