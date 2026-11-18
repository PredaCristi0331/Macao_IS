#pragma once

#include "card_types.hpp"
#include "card.hpp"

namespace macao {

    struct GameEvent {
        GameEventType type{ GameEventType::GameStarted };
        GamePhase phase{ GamePhase::WaitingToStart };

        bool playedByHuman{ false };
        bool calledCorrectly{ false };
        bool humanWon{ false };

        int penaltyCards{ 0 };
        Card card{};
    };

} // namespace macao