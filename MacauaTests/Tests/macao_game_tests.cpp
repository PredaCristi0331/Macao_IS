#include <stdexcept>

#include <gtest/gtest.h>

#include "card_rules.hpp"
#include "imacao_game.hpp"

using namespace macao;

namespace {

int findUnplayableCardIndex(const IMacaoGame& game) {
    const Card top = game.getTopDiscardCard();
    for (int i = 0; i < game.getPlayerCardCount(); ++i) {
        const Card candidate = game.getPlayerCard(i);
        if (!CardRules::canPlay(
                candidate,
                top,
                game.getPenaltyCards(),
                game.getRequestedSuit())) {
            return i;
        }
    }
    return -1;
}

int findCardWithRank(const IMacaoGame& game, CardRank rank) {
    for (int i = 0; i < game.getPlayerCardCount(); ++i) {
        if (game.getPlayerCard(i).rank == rank) {
            return i;
        }
    }
    return -1;
}

}

TEST(MacaoGameTests, InitialStateBeforeStartIsWaitingToStart) {
    const auto game = createMacaoGame();

    EXPECT_EQ(game->getPhase(), GamePhase::WaitingToStart);
    EXPECT_EQ(game->getPlayerCardCount(), 0);
    EXPECT_EQ(game->getBotCardCount(), 0);
    EXPECT_EQ(game->getPenaltyCards(), 0);
    EXPECT_FALSE(game->getRequestedSuit().has_value());
}

TEST(MacaoGameTests, StartsWithFiveCardsForEachPlayer) {
    const auto game = createMacaoGame();

    game->startGame();

    EXPECT_EQ(game->getPlayerCardCount(), 5);
    EXPECT_EQ(game->getBotCardCount(), 5);
    EXPECT_EQ(game->getPhase(), GamePhase::PlayerTurn);
}

TEST(MacaoGameTests, CallingStartGameTwiceDoesNotDealAdditionalCards) {
    const auto game = createMacaoGame();

    game->startGame();
    game->startGame();

    EXPECT_EQ(game->getPlayerCardCount(), 5);
    EXPECT_EQ(game->getBotCardCount(), 5);
    EXPECT_EQ(game->getPhase(), GamePhase::PlayerTurn);
}

TEST(MacaoGameTests, ExposesValidPlayerAndTopDiscardCardsThroughApi) {
    const auto game = createMacaoGame();
    game->startGame();

    ASSERT_EQ(game->getPlayerCardCount(), 5);

    for (int i = 0; i < game->getPlayerCardCount(); ++i) {
        const Card card = game->getPlayerCard(i);
        EXPECT_GE(static_cast<int>(card.rank), static_cast<int>(CardRank::Two));
        EXPECT_LE(static_cast<int>(card.rank), static_cast<int>(CardRank::Ace));
    }

    const Card top = game->getTopDiscardCard();
    EXPECT_GE(static_cast<int>(top.rank), static_cast<int>(CardRank::Two));
    EXPECT_LE(static_cast<int>(top.rank), static_cast<int>(CardRank::Ace));
    EXPECT_THROW(game->getPlayerCard(-1), std::out_of_range);
    EXPECT_THROW(game->getPlayerCard(5), std::out_of_range);
}

TEST(MacaoGameTests, CannotDrawOrPlayBeforeGameStarts) {
    const auto game = createMacaoGame();

    EXPECT_FALSE(game->drawCard());
    EXPECT_FALSE(game->playCard(0));
    EXPECT_FALSE(game->callMacao());
}

TEST(MacaoGameTests, CannotPlayInvalidHandIndex) {
    const auto game = createMacaoGame();
    game->startGame();

    EXPECT_FALSE(game->playCard(-1));
    EXPECT_FALSE(game->playCard(5));
    EXPECT_FALSE(game->playCard(100));
    EXPECT_EQ(game->getPlayerCardCount(), 5);
}

TEST(MacaoGameTests, MacaoCallIsRejectedBeforeHavingOneCard) {
    const auto game = createMacaoGame();
    game->startGame();

    EXPECT_FALSE(game->callMacao());
}

TEST(MacaoGameTests, RejectsUnplayableCardFromPlayerHand) {
    for (int attempt = 0; attempt < 200; ++attempt) {
        const auto game = createMacaoGame();
        game->startGame();

        const int unplayableIndex = findUnplayableCardIndex(*game);
        if (unplayableIndex >= 0) {
            const Card topBefore = game->getTopDiscardCard();
            EXPECT_FALSE(game->playCard(unplayableIndex));
            EXPECT_EQ(game->getPlayerCardCount(), 5);
            EXPECT_EQ(game->getTopDiscardCard(), topBefore);
            EXPECT_EQ(game->getPhase(), GamePhase::PlayerTurn);
            return;
        }
    }

    FAIL();
}

TEST(MacaoGameTests, RejectsAceWithoutRequestedSuitAndAcceptsAceWithRequestedSuit) {
    for (int attempt = 0; attempt < 300; ++attempt) {
        const auto game = createMacaoGame();
        game->startGame();

        const int aceIndex = findCardWithRank(*game, CardRank::Ace);
        if (aceIndex >= 0) {
            EXPECT_FALSE(game->playCard(aceIndex, std::nullopt));
            EXPECT_EQ(game->getPlayerCardCount(), 5);

            EXPECT_TRUE(game->playCard(aceIndex, CardSuit::Spades));
            EXPECT_EQ(game->getRequestedSuit(), CardSuit::Spades);
            return;
        }
    }

    FAIL();
}

TEST(MacaoGameTests, DrawsCardDuringPlayerTurnAndAdvancesBotAfterDelay) {
    const auto game = createMacaoGame();
    game->startGame();

    const int initialCardCount = game->getPlayerCardCount();
    EXPECT_TRUE(game->drawCard());
    EXPECT_EQ(game->getPlayerCardCount(), initialCardCount + 1);
    EXPECT_EQ(game->getPhase(), GamePhase::BotTurn);

    game->update(0.5);
    EXPECT_EQ(game->getPhase(), GamePhase::BotTurn);

    game->update(1.5);
    EXPECT_TRUE(
        game->getPhase() == GamePhase::PlayerTurn ||
        game->getPhase() == GamePhase::GameOver
    );
}
