#pragma once

#include <optional>

#include "card.hpp"
#include "card_types.hpp"

namespace macao {

    class CardRules {
    public:
        static bool canPlay(
            const Card& card,
            const Card& topCard,
            int activePenalty,
            std::optional<CardSuit> requestedSuit = std::nullopt,
            int pendingSkips = 0
        ) noexcept;
    };

} // namespace macao