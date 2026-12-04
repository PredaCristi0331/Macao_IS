#pragma once

#include <gmock/gmock.h>

#include "imacao_observer.hpp"

namespace macao::tests {

class MockMacaoObserver : public macao::IMacaoObserver {
public:
    MOCK_METHOD(
        void,
        onCardPlayed,
        (const macao::Card&, bool),
        (override)
    );

    MOCK_METHOD(
        void,
        onCardDrawn,
        (bool),
        (override)
    );

    MOCK_METHOD(
        void,
        onTurnChanged,
        (macao::GamePhase),
        (override)
    );

    MOCK_METHOD(
        void,
        onPenaltyAccumulated,
        (int),
        (override)
    );

    MOCK_METHOD(
        void,
        onMacaoCalled,
        (bool, bool),
        (override)
    );

    MOCK_METHOD(
        void,
        onGameOver,
        (bool),
        (override)
    );
};

}
