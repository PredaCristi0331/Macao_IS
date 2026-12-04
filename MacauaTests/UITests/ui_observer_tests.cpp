#include <gtest/gtest.h>

#include "macao_observer.hpp"

using namespace macao;
using namespace macao::ui;

TEST(UiObserverTests, UpdatesStatusMessageOnCardPlayedAndDrawn) {
    MacaoObserver uiObserver;

    uiObserver.onCardPlayed({CardSuit::Hearts, CardRank::Seven}, true);
    EXPECT_EQ(uiObserver.message(), "Ai jucat o carte.");

    uiObserver.onCardPlayed({CardSuit::Clubs, CardRank::Seven}, false);
    EXPECT_EQ(uiObserver.message(), "Botul a jucat o carte.");

    uiObserver.onCardDrawn(true);
    EXPECT_EQ(uiObserver.message(), "Ai tras o carte.");

    uiObserver.onCardDrawn(false);
    EXPECT_EQ(uiObserver.message(), "Botul a tras o carte.");
}

TEST(UiObserverTests, UpdatesStatusMessageAcrossAllGamePhases) {
    MacaoObserver uiObserver;

    uiObserver.onTurnChanged(GamePhase::WaitingToStart);
    EXPECT_EQ(uiObserver.message(), "Jocul asteapta pornirea.");

    uiObserver.onTurnChanged(GamePhase::PlayerTurn);
    EXPECT_EQ(uiObserver.message(), "Este randul tau.");

    uiObserver.onTurnChanged(GamePhase::BotTurn);
    EXPECT_EQ(uiObserver.message(), "Este randul botului.");

    uiObserver.onTurnChanged(GamePhase::GameOver);
    EXPECT_EQ(uiObserver.message(), "Jocul s-a terminat.");
}

TEST(UiObserverTests, StoresPenaltyCountAndHandlesMacaoAndGameOverMessages) {
    MacaoObserver uiObserver;

    EXPECT_EQ(uiObserver.penaltyCards(), 0);

    uiObserver.onPenaltyAccumulated(5);
    EXPECT_EQ(uiObserver.penaltyCards(), 5);
    EXPECT_EQ(uiObserver.message(), "Penalizare activa.");

    uiObserver.onMacaoCalled(true, true);
    EXPECT_EQ(uiObserver.message(), "Ai anuntat Macao!");

    uiObserver.onMacaoCalled(true, false);
    EXPECT_EQ(uiObserver.message(), "Ai uitat Macao: tragi 5 carti.");

    uiObserver.onMacaoCalled(false, true);
    EXPECT_EQ(uiObserver.message(), "Botul a anuntat Macao.");

    uiObserver.onGameOver(true);
    EXPECT_EQ(uiObserver.message(), "Ai castigat!");

    uiObserver.onGameOver(false);
    EXPECT_EQ(uiObserver.message(), "Botul a castigat.");
}
