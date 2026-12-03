#include <stdexcept>

#include <gtest/gtest.h>

#include "hand.hpp"

using namespace macao;

TEST(HandTests, StartsEmptyWithNoValidIndices) {
    Hand hand;

    EXPECT_EQ(hand.size(), 0);
    EXPECT_FALSE(hand.contains(-1));
    EXPECT_FALSE(hand.contains(0));
    EXPECT_FALSE(hand.contains(1));
}

TEST(HandTests, AddsCardsAndAccessesFirstMiddleAndLastElements) {
    Hand hand;
    const Card first{CardSuit::Hearts, CardRank::Two};
    const Card middle{CardSuit::Clubs, CardRank::Eight};
    const Card last{CardSuit::Spades, CardRank::Ace};

    hand.add(first);
    hand.add(middle);
    hand.add(last);

    ASSERT_EQ(hand.size(), 3);
    EXPECT_EQ(hand.at(0), first);
    EXPECT_EQ(hand.at(1), middle);
    EXPECT_EQ(hand.at(2), last);
}

TEST(HandTests, ContainsChecksEquivalencePartitionsAndBoundaries) {
    Hand hand;
    hand.add({CardSuit::Hearts, CardRank::Five});
    hand.add({CardSuit::Diamonds, CardRank::King});

    EXPECT_FALSE(hand.contains(-10));
    EXPECT_FALSE(hand.contains(-1));
    EXPECT_TRUE(hand.contains(0));
    EXPECT_TRUE(hand.contains(1));
    EXPECT_FALSE(hand.contains(2));
    EXPECT_FALSE(hand.contains(50));
}

TEST(HandTests, AtThrowsOutOfRangeForInvalidIndices) {
    Hand hand;
    hand.add({CardSuit::Clubs, CardRank::Ten});

    EXPECT_THROW(hand.at(-1), std::out_of_range);
    EXPECT_THROW(hand.at(1), std::out_of_range);
    EXPECT_THROW(hand.at(100), std::out_of_range);
}

TEST(HandTests, RemoveAtDeletesTargetAndShiftsRemainingCards) {
    Hand hand;
    const Card first{CardSuit::Hearts, CardRank::Three};
    const Card middle{CardSuit::Diamonds, CardRank::Jack};
    const Card last{CardSuit::Clubs, CardRank::Queen};

    hand.add(first);
    hand.add(middle);
    hand.add(last);

    EXPECT_TRUE(hand.removeAt(1));
    ASSERT_EQ(hand.size(), 2);
    EXPECT_EQ(hand.at(0), first);
    EXPECT_EQ(hand.at(1), last);

    EXPECT_TRUE(hand.removeAt(0));
    ASSERT_EQ(hand.size(), 1);
    EXPECT_EQ(hand.at(0), last);

    EXPECT_TRUE(hand.removeAt(0));
    EXPECT_EQ(hand.size(), 0);
}

TEST(HandTests, RemoveAtRejectsOutOfBoundsIndex) {
    Hand hand;
    hand.add({CardSuit::Spades, CardRank::Seven});

    EXPECT_FALSE(hand.removeAt(-1));
    EXPECT_FALSE(hand.removeAt(1));
    EXPECT_EQ(hand.size(), 1);
}
