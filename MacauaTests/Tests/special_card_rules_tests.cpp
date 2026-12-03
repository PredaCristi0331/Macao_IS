#include <gtest/gtest.h>

#include "special_card_rules.hpp"

using namespace macao;

TEST(SpecialCardRulesTests, TwoAddsTwoCards) {
    const Card card{CardSuit::Hearts, CardRank::Two};

    EXPECT_TRUE(SpecialCardRules::isPenaltyCard(card));
    EXPECT_EQ(SpecialCardRules::penaltyValue(card), 2);
    EXPECT_FALSE(SpecialCardRules::isSkipCard(card));
    EXPECT_FALSE(SpecialCardRules::isSuitChangingCard(card));
}

TEST(SpecialCardRulesTests, ThreeAddsThreeCards) {
    const Card card{CardSuit::Clubs, CardRank::Three};

    EXPECT_TRUE(SpecialCardRules::isPenaltyCard(card));
    EXPECT_EQ(SpecialCardRules::penaltyValue(card), 3);
    EXPECT_FALSE(SpecialCardRules::isSkipCard(card));
    EXPECT_FALSE(SpecialCardRules::isSuitChangingCard(card));
}

TEST(SpecialCardRulesTests, FourSkipsNextPlayer) {
    const Card card{CardSuit::Spades, CardRank::Four};

    EXPECT_TRUE(SpecialCardRules::isSkipCard(card));
    EXPECT_FALSE(SpecialCardRules::isPenaltyCard(card));
    EXPECT_EQ(SpecialCardRules::penaltyValue(card), 0);
}

TEST(SpecialCardRulesTests, AceChangesSuit) {
    const Card card{CardSuit::Diamonds, CardRank::Ace};

    EXPECT_TRUE(SpecialCardRules::isSuitChangingCard(card));
    EXPECT_FALSE(SpecialCardRules::isPenaltyCard(card));
    EXPECT_FALSE(SpecialCardRules::isSkipCard(card));
    EXPECT_EQ(SpecialCardRules::penaltyValue(card), 0);
}

TEST(SpecialCardRulesTests, NormalCardsHaveNoSpecialEffect) {
    const Card card{CardSuit::Hearts, CardRank::Ten};

    EXPECT_FALSE(SpecialCardRules::isPenaltyCard(card));
    EXPECT_FALSE(SpecialCardRules::isSkipCard(card));
    EXPECT_FALSE(SpecialCardRules::isSuitChangingCard(card));
    EXPECT_EQ(SpecialCardRules::penaltyValue(card), 0);
}
