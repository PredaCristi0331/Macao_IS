#include <gtest/gtest.h>

#include "card_rules.hpp"

using namespace macao;

TEST(CardRulesTests, AllowsSameSuit) {
    const Card top{CardSuit::Hearts, CardRank::Five};
    const Card played{CardSuit::Hearts, CardRank::King};

    EXPECT_TRUE(CardRules::canPlay(played, top, 0));
}

TEST(CardRulesTests, AllowsSameRank) {
    const Card top{CardSuit::Hearts, CardRank::Five};
    const Card played{CardSuit::Spades, CardRank::Five};

    EXPECT_TRUE(CardRules::canPlay(played, top, 0));
}

TEST(CardRulesTests, AllowsAceOverNormalCard) {
    const Card top{CardSuit::Hearts, CardRank::Five};
    const Card played{CardSuit::Clubs, CardRank::Ace};

    EXPECT_TRUE(CardRules::canPlay(played, top, 0));
}

TEST(CardRulesTests, RejectsInvalidCard) {
    const Card top{CardSuit::Hearts, CardRank::Five};
    const Card played{CardSuit::Clubs, CardRank::King};

    EXPECT_FALSE(CardRules::canPlay(played, top, 0));
}

TEST(CardRulesTests, EnforcesRequestedSuitWhenActive) {
    const Card topAce{CardSuit::Diamonds, CardRank::Ace};
    const Card matchingRequested{CardSuit::Spades, CardRank::Seven};
    const Card matchingOriginalAceSuit{CardSuit::Diamonds, CardRank::Seven};

    EXPECT_TRUE(CardRules::canPlay(matchingRequested, topAce, 0, CardSuit::Spades));
    EXPECT_FALSE(CardRules::canPlay(matchingOriginalAceSuit, topAce, 0, CardSuit::Spades));
}

TEST(CardRulesTests, AllowsAnotherAceWhenSuitIsRequested) {
    const Card topAce{CardSuit::Diamonds, CardRank::Ace};
    const Card anotherAce{CardSuit::Hearts, CardRank::Ace};

    EXPECT_TRUE(CardRules::canPlay(anotherAce, topAce, 0, CardSuit::Clubs));
}

TEST(CardRulesTests, DuringActivePenaltyAllowsOnlyMatchingPenaltyCards) {
    const Card topTwo{CardSuit::Hearts, CardRank::Two};
    const Card sameSuitThree{CardSuit::Hearts, CardRank::Three};
    const Card sameRankTwo{CardSuit::Spades, CardRank::Two};
    const Card mismatchedSuitThree{CardSuit::Clubs, CardRank::Three};
    const Card sameSuitNormal{CardSuit::Hearts, CardRank::King};
    const Card aceCard{CardSuit::Hearts, CardRank::Ace};

    EXPECT_TRUE(CardRules::canPlay(sameSuitThree, topTwo, 2));
    EXPECT_TRUE(CardRules::canPlay(sameRankTwo, topTwo, 2));
    EXPECT_FALSE(CardRules::canPlay(mismatchedSuitThree, topTwo, 2));
    EXPECT_FALSE(CardRules::canPlay(sameSuitNormal, topTwo, 2));
    EXPECT_FALSE(CardRules::canPlay(aceCard, topTwo, 2));
}

TEST(CardRulesTests, DuringPendingSkipsAllowsOnlyFourCard) {
    const Card topFour{CardSuit::Hearts, CardRank::Four};
    const Card counterFour{CardSuit::Spades, CardRank::Four};
    const Card sameSuitKing{CardSuit::Hearts, CardRank::King};
    const Card aceCard{CardSuit::Diamonds, CardRank::Ace};

    EXPECT_TRUE(CardRules::canPlay(counterFour, topFour, 0, std::nullopt, 1));
    EXPECT_FALSE(CardRules::canPlay(sameSuitKing, topFour, 0, std::nullopt, 1));
    EXPECT_FALSE(CardRules::canPlay(aceCard, topFour, 0, std::nullopt, 1));
}
