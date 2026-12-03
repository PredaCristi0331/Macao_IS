#include <gtest/gtest.h>

#include "penalty_rules.hpp"

using namespace macao;

TEST(PenaltyRulesTests, PenaltiesAreAccumulated) {
    const Card two{CardSuit::Hearts, CardRank::Two};
    const Card three{CardSuit::Clubs, CardRank::Three};

    int penalty = 0;
    penalty = PenaltyRules::addPenalty(penalty, two);
    penalty = PenaltyRules::addPenalty(penalty, three);

    EXPECT_EQ(penalty, 5);
}

TEST(PenaltyRulesTests, NormalCardLeavesPenaltyUnchanged) {
    const Card king{CardSuit::Spades, CardRank::King};

    EXPECT_EQ(PenaltyRules::addPenalty(0, king), 0);
    EXPECT_EQ(PenaltyRules::addPenalty(4, king), 4);
}

TEST(PenaltyRulesTests, NegativePenaltyInputIsNormalizedToZero) {
    const Card two{CardSuit::Diamonds, CardRank::Two};
    const Card queen{CardSuit::Hearts, CardRank::Queen};

    EXPECT_EQ(PenaltyRules::addPenalty(-5, two), 2);
    EXPECT_EQ(PenaltyRules::addPenalty(-3, queen), 0);
}

TEST(PenaltyRulesTests, HasActivePenaltyDetectsBoundaries) {
    EXPECT_FALSE(PenaltyRules::hasActivePenalty(-2));
    EXPECT_FALSE(PenaltyRules::hasActivePenalty(0));
    EXPECT_TRUE(PenaltyRules::hasActivePenalty(1));
    EXPECT_TRUE(PenaltyRules::hasActivePenalty(5));
}

TEST(PenaltyRulesTests, PenaltyCardCanCounterActivePenalty) {
    const Card two{CardSuit::Spades, CardRank::Two};
    const Card three{CardSuit::Hearts, CardRank::Three};

    EXPECT_TRUE(PenaltyRules::canCounterPenalty(two, 4));
    EXPECT_TRUE(PenaltyRules::canCounterPenalty(three, 2));
}

TEST(PenaltyRulesTests, NormalCardCannotCounterActivePenalty) {
    const Card king{CardSuit::Spades, CardRank::King};
    const Card four{CardSuit::Clubs, CardRank::Four};
    const Card ace{CardSuit::Diamonds, CardRank::Ace};

    EXPECT_FALSE(PenaltyRules::canCounterPenalty(king, 4));
    EXPECT_FALSE(PenaltyRules::canCounterPenalty(four, 2));
    EXPECT_FALSE(PenaltyRules::canCounterPenalty(ace, 3));
}

TEST(PenaltyRulesTests, AnyCardIsAllowedByPenaltyCheckWhenNoPenaltyIsActive) {
    const Card king{CardSuit::Spades, CardRank::King};

    EXPECT_TRUE(PenaltyRules::canCounterPenalty(king, 0));
    EXPECT_TRUE(PenaltyRules::canCounterPenalty(king, -1));
}
