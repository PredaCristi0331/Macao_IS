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
    hand.add({CardSuit::Hearts, CardRank::Three});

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

TEST(BotStrategyTests, RespectsRequestedSuitAndPendingSkips) {
    Hand hand;
    hand.add({CardSuit::Diamonds, CardRank::Seven});
    hand.add({CardSuit::Clubs, CardRank::Seven});
    hand.add({CardSuit::Spades, CardRank::Four});

    const Card topAce{CardSuit::Diamonds, CardRank::Ace};
    EXPECT_EQ(
        BotStrategy::chooseCardIndex(hand, topAce, 0, CardSuit::Clubs, 0),
        1
    );

    const Card topFour{CardSuit::Hearts, CardRank::Four};
    EXPECT_EQ(
        BotStrategy::chooseCardIndex(hand, topFour, 0, std::nullopt, 1),
        2
    );
}
