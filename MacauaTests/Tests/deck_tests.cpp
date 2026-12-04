#include <algorithm>
#include <vector>

#include <gtest/gtest.h>

#include "deck.hpp"

using namespace macao;

TEST(DeckTests, Contains52CardsInitially) {
    Deck deck;

    EXPECT_FALSE(deck.empty());
    EXPECT_EQ(deck.size(), 52);
}

TEST(DeckTests, ContainsAll52UniqueStandardCards) {
    Deck deck;
    std::vector<Card> drawnCards;

    while (const auto card = deck.draw()) {
        drawnCards.push_back(*card);
    }

    ASSERT_EQ(drawnCards.size(), 52u);

    for (int suit = 0; suit < 4; ++suit) {
        for (int rank = 2; rank <= 14; ++rank) {
            const Card expected{
                static_cast<CardSuit>(suit),
                static_cast<CardRank>(rank)
            };
            const auto count = std::count(
                drawnCards.begin(),
                drawnCards.end(),
                expected
            );
            EXPECT_EQ(count, 1);
        }
    }
}

TEST(DeckTests, DrawingRemovesCard) {
    Deck deck;

    const auto card = deck.draw();

    EXPECT_TRUE(card.has_value());
    EXPECT_EQ(deck.size(), 51);
}

TEST(DeckTests, EmptyDeckReturnsNoCard) {
    Deck deck;

    for (int i = 0; i < 52; ++i) {
        EXPECT_TRUE(deck.draw().has_value());
    }

    EXPECT_TRUE(deck.empty());
    EXPECT_EQ(deck.size(), 0);
    EXPECT_FALSE(deck.draw().has_value());
}

TEST(DeckTests, AcceptsRecycledCards) {
    Deck deck;
    ASSERT_TRUE(deck.draw().has_value());

    deck.addCards({
        {CardSuit::Hearts, CardRank::Ace},
        {CardSuit::Spades, CardRank::Four}
    });

    EXPECT_EQ(deck.size(), 53);
}

TEST(DeckTests, CanAddRecycledCards) {
    Deck deck;
    deck.draw();

    deck.addCards({
        {CardSuit::Hearts, CardRank::Ace},
        {CardSuit::Spades, CardRank::Four}
    });

    EXPECT_EQ(deck.size(), 53);

    const auto topDrawn = deck.draw();
    ASSERT_TRUE(topDrawn.has_value());
    EXPECT_EQ(*topDrawn, (Card{CardSuit::Spades, CardRank::Four}));
}

TEST(DeckTests, AddingEmptyCardListKeepsSizeUnchanged) {
    Deck deck;
    deck.draw();
    deck.draw();

    deck.addCards({});

    EXPECT_EQ(deck.size(), 50);
}

TEST(DeckTests, ShufflePreservesSizeAndCardSet) {
    Deck deck;
    deck.shuffle();

    EXPECT_EQ(deck.size(), 52);

    std::vector<Card> cardsAfterShuffle;
    while (const auto card = deck.draw()) {
        cardsAfterShuffle.push_back(*card);
    }

    ASSERT_EQ(cardsAfterShuffle.size(), 52u);
    for (int suit = 0; suit < 4; ++suit) {
        for (int rank = 2; rank <= 14; ++rank) {
            const Card expected{
                static_cast<CardSuit>(suit),
                static_cast<CardRank>(rank)
            };
            EXPECT_EQ(
                std::count(cardsAfterShuffle.begin(), cardsAfterShuffle.end(), expected),
                1
            );
        }
    }
}
