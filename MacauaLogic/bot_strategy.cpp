#include "bot_strategy.hpp"

#include "card_rules.hpp"
#include"pch.h"

namespace macao {

    int BotStrategy::chooseCardIndex(
        const Hand& hand,
        const Card& topCard,
        int activePenalty
    ) noexcept {
        for (int index = 0; index < hand.size(); ++index) {
            if (CardRules::canPlay(
                hand.at(index),
                topCard,
                activePenalty)) {
                return index;
            }
        }

        return -1;
    }

} // namespace macao