#pragma once

#include <optional>
#include "hand.hpp"
#include "card.hpp"
#include "card_types.hpp"

namespace macao {

    class BotStrategy {
    public:
        static int chooseCardIndex(
            const Hand& hand,
            const Card& topCard,
            int activePenalty,
            std::optional<CardSuit> requestedSuit = std::nullopt,
            int pendingSkips = 0
        ) noexcept;
    };

} // namespace macao