#pragma once

#include "hand.hpp"
#include "card.hpp"


namespace macao {

    class BotStrategy {
    public:
        static int chooseCardIndex(
            const Hand& hand,
            const Card& topCard,
            int activePenalty
        ) noexcept;
    };

} // namespace macao