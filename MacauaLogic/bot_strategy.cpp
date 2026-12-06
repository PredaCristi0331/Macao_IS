#include "pch.h"
#include "bot_strategy.hpp"

#include "card_rules.hpp"

namespace macao {

    int BotStrategy::chooseCardIndex(
        const Hand& hand,
        const Card& topCard,
        int activePenalty,
        std::optional<CardSuit> requestedSuit,
        int pendingSkips
    ) noexcept {
        for (int index = 0; index < hand.size(); ++index) {
            if (CardRules::canPlay(
                hand.at(index),
                topCard,
                activePenalty,
                requestedSuit,
                pendingSkips)) {
                return index;
            }
        }

        return -1;
    }

} // namespace macao