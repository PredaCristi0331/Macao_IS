#include <gtest/gtest.h>

#include "bot_strategy.hpp"
#include "hand.hpp"

using namespace macao;

TEST(BotStrategyTests, ReturnsMinusOneForEmptyHand) {
    Hand hand;
    const Card top{CardSuit::Hearts, CardRank::Queen};

    EXPECT_EQ(BotStrategy::chooseCardIndex(hand, top, 0), -1);
}

TEST(BotStrategyTests, ChoosesPlayableCard) {
    Hand hand;
    hand.add({CardSuit::Clubs, CardRank::King});
    hand.add({CardSuit::Hearts, CardRank::Five});

    const Card top{CardSuit::Hearts, CardRank::Queen};

    EXPECT_EQ(BotStrategy::chooseCardIndex(hand, top, 0), 1);
}

TEST(BotStrategyTests, SelectsFirstPlayableCardWhenMultipleExist) {
    Hand hand;
    hand.add({CardSuit::Spades, CardRank::Queen});
    hand.add({CardSuit::Hearts, CardRank::Five});

    const Card top{CardSuit::Hearts, CardRank::Queen};

    EXPECT_EQ(BotStrategy::chooseCardIndex(hand, top, 0), 0);
}

TEST(BotStrategyTests, ReturnsMinusOneWhenNoCardIsPlayable) {
    Hand hand;
    hand.add({CardSuit::Clubs, CardRank::King});
    hand.add({CardSuit::Spades, CardRank::Seven});

    const Card top{CardSuit::Hearts, CardRank::Queen};

    EXPECT_EQ(BotStrategy::chooseCardIndex(hand, top, 0), -1);
}

TEST(BotStrategyTests, ChoosesAceWhenNoSuitOrRankMatches) {
    Hand hand;
    hand.add({CardSuit::Clubs, CardRank::Nine});
    hand.add({CardSuit::Diamonds, CardRank::Ace});

    const Card top{CardSuit::Spades, CardRank::Six};

    EXPECT_EQ(BotStrategy::chooseCardIndex(hand, top, 0), 1);
}

TEST(BotStrategyTests, ChoosesPenaltyCardDuringPenalty) {
    Hand hand;
    hand.add({CardSuit::Hearts, CardRank::King});
    hand.add({CardSuit::Hearts, CardRank::Ace});
    hand.add({CardSuit::Clubs, CardRank::Two});

    const Card top{CardSuit::Hearts, CardRank::Two};

    EXPECT_EQ(BotStrategy::chooseCardIndex(hand, top, 2), 2);
}

TEST(BotStrategyTests, ReturnsMinusOneDuringPenaltyWithoutCounterCard) {
    Hand hand;
    hand.add({CardSuit::Hearts, CardRank::King});
    hand.add({CardSuit::Diamonds, CardRank::Ace});

    const Card top{CardSuit::Hearts, CardRank::Three};

    EXPECT_EQ(BotStrategy::chooseCardIndex(hand, top, 3), -1);
}
