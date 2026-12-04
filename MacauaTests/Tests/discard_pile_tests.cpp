#include <stdexcept>

#include <gtest/gtest.h>

#include "discard_pile.hpp"

using namespace macao;

TEST(DiscardPileTests, StartsEmptyAndThrowsOnTopAccess) {
    DiscardPile pile;

    EXPECT_TRUE(pile.empty());
    EXPECT_EQ(pile.size(), 0);
    EXPECT_THROW(pile.top(), std::logic_error);
}

TEST(DiscardPileTests, PlacingCardsUpdatesSizeAndTopCard) {
    DiscardPile pile;
    const Card first{CardSuit::Diamonds, CardRank::Six};
    const Card second{CardSuit::Spades, CardRank::Queen};

    pile.place(first);
    EXPECT_FALSE(pile.empty());
    EXPECT_EQ(pile.size(), 1);
    EXPECT_EQ(pile.top(), first);

    pile.place(second);
    EXPECT_EQ(pile.size(), 2);
    EXPECT_EQ(pile.top(), second);
}

TEST(DiscardPileTests, DoesNotRecycleWhenOnlyTopCardExists) {
    DiscardPile pile;
    pile.place({CardSuit::Hearts, CardRank::Ace});

    EXPECT_TRUE(pile.takeAllExceptTop().empty());
    EXPECT_EQ(pile.size(), 1);
}

TEST(DiscardPileTests, RecyclingEmptyOrSingleCardPileReturnsNothing) {
    DiscardPile pile;
    EXPECT_TRUE(pile.takeAllExceptTop().empty());

    const Card onlyCard{CardSuit::Hearts, CardRank::Nine};
    pile.place(onlyCard);

    const auto recycled = pile.takeAllExceptTop();
    EXPECT_TRUE(recycled.empty());
    EXPECT_EQ(pile.size(), 1);
    EXPECT_EQ(pile.top(), onlyCard);
}

TEST(DiscardPileTests, RecyclesAllCardsExceptTop) {
    DiscardPile pile;

    pile.place({CardSuit::Hearts, CardRank::Two});
    pile.place({CardSuit::Clubs, CardRank::King});
    pile.place({CardSuit::Spades, CardRank::Seven});

    const auto recycled = pile.takeAllExceptTop();

    ASSERT_EQ(recycled.size(), 2);
    EXPECT_EQ(recycled[0].rank, CardRank::Two);
    EXPECT_EQ(recycled[1].rank, CardRank::King);
    EXPECT_EQ(pile.size(), 1);
    EXPECT_EQ(pile.top().rank, CardRank::Seven);
}

TEST(DiscardPileTests, KeepsTopCardWhenRecycling) {
    DiscardPile pile;
    pile.place({CardSuit::Hearts, CardRank::Two});
    pile.place({CardSuit::Diamonds, CardRank::Seven});
    pile.place({CardSuit::Clubs, CardRank::King});

    const auto recycled = pile.takeAllExceptTop();

    ASSERT_EQ(recycled.size(), 2u);
    EXPECT_EQ(pile.size(), 1);
    EXPECT_EQ(pile.top(), (Card{CardSuit::Clubs, CardRank::King}));
    EXPECT_EQ(recycled[0], (Card{CardSuit::Hearts, CardRank::Two}));
    EXPECT_EQ(recycled[1], (Card{CardSuit::Diamonds, CardRank::Seven}));
}
