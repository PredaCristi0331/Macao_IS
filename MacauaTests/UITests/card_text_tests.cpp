#include <gtest/gtest.h>

#include "card_text.hpp"

using namespace macao;
using namespace macao::ui;

TEST(CardTextUiTests, FormatsNumericRanksAndAllSuits) {
    EXPECT_EQ(getCardText({CardSuit::Hearts, CardRank::Two}), "2H");
    EXPECT_EQ(getCardText({CardSuit::Diamonds, CardRank::Five}), "5D");
    EXPECT_EQ(getCardText({CardSuit::Clubs, CardRank::Nine}), "9C");
    EXPECT_EQ(getCardText({CardSuit::Spades, CardRank::Ten}), "10S");
}

TEST(CardTextUiTests, FormatsFaceCardsAndAce) {
    EXPECT_EQ(getCardText({CardSuit::Hearts, CardRank::Jack}), "JH");
    EXPECT_EQ(getCardText({CardSuit::Diamonds, CardRank::Queen}), "QD");
    EXPECT_EQ(getCardText({CardSuit::Clubs, CardRank::King}), "KC");
    EXPECT_EQ(getCardText({CardSuit::Spades, CardRank::Ace}), "AS");
}

TEST(CardTextUiTests, HandlesUnknownEnumValuesGracefully) {
    const auto invalidRank = static_cast<CardRank>(99);
    const auto invalidSuit = static_cast<CardSuit>(99);

    EXPECT_EQ(getCardRankText(invalidRank), "?");
    EXPECT_EQ(getCardSuitText(invalidSuit), "?");
    EXPECT_EQ(getCardText({invalidSuit, invalidRank}), "??");
}
