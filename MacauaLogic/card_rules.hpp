#pragma once

#include <optional>

#include "card.hpp"


namespace macao {

    class CardRules {
    public:
        static bool canPlay(
            const Card& card,
            const Card& topCard,
            int activePenalty,
            std::optional<CardSuit> requestedSuit = std::nullopt
        ) noexcept;
    };

} // namespace macao