#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "card_rules.hpp"
#include "imacao_game.hpp"
#include "Mocks/mock_macao_observer.hpp"

using namespace macao;
using namespace macao::tests;
using namespace testing;

TEST(ObserverTests, NotifiesObserverWhenGameStarts) {
    auto game = createMacaoGame();
    MockMacaoObserver observer;

    EXPECT_CALL(
        observer,
        onTurnChanged(GamePhase::PlayerTurn)
    ).Times(1);

    game->addObserver(observer);
    game->startGame();
}

TEST(ObserverTests, DoesNotNotifyRemovedObserver) {
    auto game = createMacaoGame();
    MockMacaoObserver observer;

    EXPECT_CALL(
        observer,
        onTurnChanged(_)
    ).Times(0);

    game->addObserver(observer);
    game->removeObserver(observer);
    game->startGame();
}

TEST(ObserverTests, DoesNotRegisterObserverTwice) {
    auto game = createMacaoGame();
    MockMacaoObserver observer;

    EXPECT_CALL(
        observer,
        onTurnChanged(GamePhase::PlayerTurn)
    ).Times(1);

    game->addObserver(observer);
    game->addObserver(observer);
    game->startGame();
}

TEST(ObserverTests, NotifiesAllRegisteredObserversOnStart) {
    auto game = createMacaoGame();
    MockMacaoObserver firstObserver;
    MockMacaoObserver secondObserver;

    EXPECT_CALL(firstObserver, onTurnChanged(GamePhase::PlayerTurn)).Times(1);
    EXPECT_CALL(secondObserver, onTurnChanged(GamePhase::PlayerTurn)).Times(1);

    game->addObserver(firstObserver);
    game->addObserver(secondObserver);
    game->startGame();
}

TEST(ObserverTests, NotifiesCardDrawnAndTurnTransitionsWhenPlayerDraws) {
    auto game = createMacaoGame();
    game->startGame();

    NiceMock<MockMacaoObserver> observer;
    game->addObserver(observer);

    EXPECT_CALL(observer, onCardDrawn(true)).Times(1);
    EXPECT_CALL(observer, onTurnChanged(GamePhase::BotTurn)).Times(1);
    EXPECT_CALL(observer, onTurnChanged(GamePhase::PlayerTurn)).Times(AtLeast(0));

    EXPECT_TRUE(game->drawCard());
    game->update(2.0);
}

TEST(ObserverTests, NotifiesPenaltyAccumulatedWhenHumanPlaysPenaltyCard) {
    for (int attempt = 0; attempt < 400; ++attempt) {
        auto game = createMacaoGame();
        game->startGame();

        const Card top = game->getTopDiscardCard();
        for (int i = 0; i < game->getPlayerCardCount(); ++i) {
            const Card card = game->getPlayerCard(i);
            const bool isPenalty = (card.rank == CardRank::Two || card.rank == CardRank::Three);
            if (isPenalty && CardRules::canPlay(card, top, 0)) {
                const int expectedPenalty = (card.rank == CardRank::Two) ? 2 : 3;

                NiceMock<MockMacaoObserver> observer;
                game->addObserver(observer);

                EXPECT_CALL(observer, onPenaltyAccumulated(_)).Times(AnyNumber());
                EXPECT_CALL(observer, onPenaltyAccumulated(expectedPenalty)).Times(AtLeast(1));
                EXPECT_CALL(observer, onCardPlayed(_, false)).Times(AnyNumber());
                EXPECT_CALL(observer, onCardPlayed(card, true)).Times(1);

                ASSERT_TRUE(game->playCard(i));
                game->update(2.0);
                return;
            }
        }
    }

    FAIL();
}
