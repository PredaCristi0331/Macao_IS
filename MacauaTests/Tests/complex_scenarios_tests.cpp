#include <optional>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "card_rules.hpp"
#include "imacao_game.hpp"
#include "Mocks/mock_macao_observer.hpp"

using namespace macao;
using namespace macao::tests;
using namespace testing;

namespace {

void advanceAllBotTurns(IMacaoGame& game) {
    int guard = 0;
    while (game.getPhase() == GamePhase::BotTurn && guard < 20) {
        ++guard;
        game.update(2.0);
    }
}

int chooseBestPlayableIndex(
    const IMacaoGame& game,
    int pendingSkips,
    std::optional<CardSuit>& suitChoice
) {
    suitChoice = std::nullopt;
    const Card top = game.getTopDiscardCard();
    const int penalty = game.getPenaltyCards();
    const auto requested = game.getRequestedSuit();

    int fallbackAceIndex = -1;

    for (int i = 0; i < game.getPlayerCardCount(); ++i) {
        const Card card = game.getPlayerCard(i);
        if (!CardRules::canPlay(card, top, penalty, requested, pendingSkips)) {
            continue;
        }
        if (card.rank == CardRank::Four) {
            return i;
        }
    }

    for (int i = 0; i < game.getPlayerCardCount(); ++i) {
        const Card card = game.getPlayerCard(i);
        if (!CardRules::canPlay(card, top, penalty, requested, pendingSkips)) {
            continue;
        }
        if (card.rank == CardRank::Ace) {
            fallbackAceIndex = i;
            continue;
        }
        return i;
    }

    if (fallbackAceIndex >= 0) {
        CardSuit preferredSuit = CardSuit::Hearts;
        for (int i = 0; i < game.getPlayerCardCount(); ++i) {
            if (i != fallbackAceIndex) {
                preferredSuit = game.getPlayerCard(i).suit;
                break;
            }
        }
        suitChoice = preferredSuit;
        return fallbackAceIndex;
    }

    return -1;
}

}

TEST(ComplexScenariosTests, FourPlayedByHumanSkipsBotTurnAndNotifiesObserver) {
    for (int attempt = 0; attempt < 1000; ++attempt) {
        auto game = createMacaoGame();
        game->startGame();

        const Card top = game->getTopDiscardCard();
        int fourIndex = -1;
        Card fourCard{};
        for (int i = 0; i < game->getPlayerCardCount(); ++i) {
            const Card candidate = game->getPlayerCard(i);
            if (candidate.rank == CardRank::Four &&
                CardRules::canPlay(candidate, top, 0)) {
                fourIndex = i;
                fourCard = candidate;
                break;
            }
        }

        if (fourIndex < 0) {
            continue;
        }

        NiceMock<MockMacaoObserver> observer;
        int skipAccumulatedVal = -1;
        bool botWasSkipped = false;
        ON_CALL(observer, onSkipAccumulated(_)).WillByDefault([&skipAccumulatedVal](int s) {
            skipAccumulatedVal = s;
        });
        ON_CALL(observer, onTurnSkipped(false, 1)).WillByDefault([&botWasSkipped](bool, int) {
            botWasSkipped = true;
        });
        game->addObserver(observer);

        ASSERT_TRUE(game->playCard(fourIndex));
        EXPECT_EQ(skipAccumulatedVal, 1);
        EXPECT_EQ(game->getPhase(), GamePhase::BotTurn);

        advanceAllBotTurns(*game);

        if (botWasSkipped) {
            EXPECT_EQ(skipAccumulatedVal, 0);
            EXPECT_EQ(game->getPhase(), GamePhase::PlayerTurn);
            EXPECT_EQ(game->getPlayerCardCount(), 4);
            EXPECT_EQ(game->getBotCardCount(), 5);
            EXPECT_EQ(game->getTopDiscardCard(), fourCard);
            return;
        }
    }

    FAIL();
}

TEST(ComplexScenariosTests, PenaltyChainBotCountersHumanPenaltyAndAccumulatesForHuman) {
    for (int attempt = 0; attempt < 2000; ++attempt) {
        auto game = createMacaoGame();
        game->startGame();

        const Card top = game->getTopDiscardCard();
        int penaltyIndex = -1;
        for (int i = 0; i < game->getPlayerCardCount(); ++i) {
            const Card c = game->getPlayerCard(i);
            if ((c.rank == CardRank::Two || c.rank == CardRank::Three) &&
                CardRules::canPlay(c, top, 0)) {
                penaltyIndex = i;
                break;
            }
        }

        if (penaltyIndex < 0) {
            continue;
        }

        ASSERT_TRUE(game->playCard(penaltyIndex));
        advanceAllBotTurns(*game);

        if (game->getPhase() == GamePhase::PlayerTurn &&
            game->getPenaltyCards() >= 4) {
            const int accumulated = game->getPenaltyCards();
            for (int i = 0; i < game->getPlayerCardCount(); ++i) {
                const Card c = game->getPlayerCard(i);
                if (c.rank != CardRank::Two && c.rank != CardRank::Three) {
                    EXPECT_FALSE(game->playCard(i, CardSuit::Hearts));
                }
            }

            const int countBeforeDraw = game->getPlayerCardCount();
            EXPECT_TRUE(game->drawCard());
            EXPECT_EQ(game->getPlayerCardCount(), countBeforeDraw + accumulated);
            return;
        }
    }

    FAIL();
}

TEST(ComplexScenariosTests, PenaltyForcedOnBotMakesBotDrawExactPenaltyAndResetsCounter) {
    for (int attempt = 0; attempt < 1000; ++attempt) {
        auto game = createMacaoGame();
        game->startGame();

        const Card top = game->getTopDiscardCard();
        int penaltyIndex = -1;
        int expectedPenalty = 0;
        for (int i = 0; i < game->getPlayerCardCount(); ++i) {
            const Card c = game->getPlayerCard(i);
            if ((c.rank == CardRank::Two || c.rank == CardRank::Three) &&
                CardRules::canPlay(c, top, 0)) {
                penaltyIndex = i;
                expectedPenalty = (c.rank == CardRank::Two) ? 2 : 3;
                break;
            }
        }

        if (penaltyIndex < 0) {
            continue;
        }

        NiceMock<MockMacaoObserver> observer;
        int botDrawnCards = 0;
        ON_CALL(observer, onCardDrawn(false)).WillByDefault([&botDrawnCards](bool) {
            ++botDrawnCards;
        });
        game->addObserver(observer);

        ASSERT_TRUE(game->playCard(penaltyIndex));
        advanceAllBotTurns(*game);

        if (botDrawnCards == expectedPenalty && game->getPenaltyCards() == 0) {
            EXPECT_EQ(game->getBotCardCount(), 5 + expectedPenalty);
            EXPECT_EQ(game->getPhase(), GamePhase::PlayerTurn);
            return;
        }
    }

    FAIL();
}

TEST(ComplexScenariosTests, AceRequestedSuitPersistsWhenBotDrawsAndClearsWhenBotMatches) {
    bool verifiedPersistsWhenBotDraws = false;
    bool verifiedClearsWhenBotPlaysMatchingCard = false;

    for (int attempt = 0; attempt < 3000 && (!verifiedPersistsWhenBotDraws || !verifiedClearsWhenBotPlaysMatchingCard); ++attempt) {
        auto game = createMacaoGame();
        NiceMock<MockMacaoObserver> observer;
        int trackedSkips = 0;
        ON_CALL(observer, onSkipAccumulated(_)).WillByDefault([&trackedSkips](int s) {
            trackedSkips = s;
        });
        game->addObserver(observer);
        game->startGame();

        int aceIndex = -1;
        for (int i = 0; i < game->getPlayerCardCount(); ++i) {
            if (game->getPlayerCard(i).rank == CardRank::Ace) {
                aceIndex = i;
                break;
            }
        }

        if (aceIndex < 0) {
            continue;
        }

        CardSuit chosenSuit = CardSuit::Hearts;
        bool foundDifferentSuitNormalCard = false;
        for (int i = 0; i < game->getPlayerCardCount(); ++i) {
            if (i == aceIndex) {
                continue;
            }
            const Card c = game->getPlayerCard(i);
            if (c.rank != CardRank::Ace) {
                chosenSuit = (c.suit == CardSuit::Hearts) ? CardSuit::Spades : CardSuit::Hearts;
                foundDifferentSuitNormalCard = true;
                break;
            }
        }

        if (!foundDifferentSuitNormalCard) {
            continue;
        }

        ASSERT_TRUE(game->playCard(aceIndex, chosenSuit));
        ASSERT_EQ(game->getRequestedSuit(), chosenSuit);
        advanceAllBotTurns(*game);

        if (game->getPhase() != GamePhase::PlayerTurn ||
            game->getPenaltyCards() > 0 ||
            trackedSkips > 0) {
            continue;
        }

        if (game->getBotCardCount() == 6 && !verifiedPersistsWhenBotDraws) {
            ASSERT_EQ(game->getRequestedSuit(), chosenSuit);
            for (int i = 0; i < game->getPlayerCardCount(); ++i) {
                const Card c = game->getPlayerCard(i);
                if (c.rank != CardRank::Ace && c.suit != chosenSuit) {
                    EXPECT_FALSE(game->playCard(i));
                    verifiedPersistsWhenBotDraws = true;
                    break;
                }
            }
        } else if (game->getBotCardCount() == 4 &&
                   game->getTopDiscardCard().rank != CardRank::Ace &&
                   !verifiedClearsWhenBotPlaysMatchingCard) {
            EXPECT_FALSE(game->getRequestedSuit().has_value());
            EXPECT_EQ(game->getTopDiscardCard().suit, chosenSuit);
            verifiedClearsWhenBotPlaysMatchingCard = true;
        }
    }

    EXPECT_TRUE(verifiedPersistsWhenBotDraws);
    EXPECT_TRUE(verifiedClearsWhenBotPlaysMatchingCard);
}

TEST(ComplexScenariosTests, MacaoAnnouncementWorkflowAtSingleRemainingCard) {
    for (int attempt = 0; attempt < 3000; ++attempt) {
        auto game = createMacaoGame();
        NiceMock<MockMacaoObserver> tracker;
        int trackedSkips = 0;
        ON_CALL(tracker, onSkipAccumulated(_)).WillByDefault([&trackedSkips](int s) {
            trackedSkips = s;
        });
        game->addObserver(tracker);
        game->startGame();

        while (game->getPhase() == GamePhase::PlayerTurn &&
               game->getPlayerCardCount() > 1) {
            std::optional<CardSuit> suitChoice;
            const int idx = chooseBestPlayableIndex(*game, trackedSkips, suitChoice);
            if (idx < 0) {
                break;
            }
            ASSERT_TRUE(game->playCard(idx, suitChoice));
            if (game->getPlayerCardCount() > 1) {
                advanceAllBotTurns(*game);
            }
        }

        if (game->getPhase() == GamePhase::PlayerTurn &&
            game->getPlayerCardCount() == 1) {
            EXPECT_FALSE(game->drawCard());

            NiceMock<MockMacaoObserver> observer;
            game->addObserver(observer);
            EXPECT_CALL(observer, onMacaoCalled(true, true)).Times(1);

            EXPECT_TRUE(game->callMacao());
            EXPECT_FALSE(game->callMacao());
            return;
        }
    }

    FAIL();
}

TEST(ComplexScenariosTests, ForgettingMacaoCallAfterThreeSecondTimeoutPenalizesPlayerWithFiveCards) {
    for (int attempt = 0; attempt < 3000; ++attempt) {
        auto game = createMacaoGame();
        NiceMock<MockMacaoObserver> tracker;
        int trackedSkips = 0;
        ON_CALL(tracker, onSkipAccumulated(_)).WillByDefault([&trackedSkips](int s) {
            trackedSkips = s;
        });
        game->addObserver(tracker);
        game->startGame();

        while (game->getPhase() == GamePhase::PlayerTurn &&
               game->getPlayerCardCount() > 1) {
            std::optional<CardSuit> suitChoice;
            const int idx = chooseBestPlayableIndex(*game, trackedSkips, suitChoice);
            if (idx < 0) {
                break;
            }
            ASSERT_TRUE(game->playCard(idx, suitChoice));
            if (game->getPlayerCardCount() > 1) {
                advanceAllBotTurns(*game);
            }
        }

        if (game->getPhase() == GamePhase::PlayerTurn &&
            game->getPlayerCardCount() == 1) {
            NiceMock<MockMacaoObserver> observer;
            game->addObserver(observer);

            EXPECT_CALL(observer, onMacaoCalled(false, false)).Times(1);
            EXPECT_CALL(observer, onCardDrawn(false)).Times(AnyNumber());
            EXPECT_CALL(observer, onCardDrawn(true)).Times(5);

            game->update(1.5);
            EXPECT_EQ(game->getPlayerCardCount(), 1);

            game->update(2.0);
            EXPECT_EQ(game->getPlayerCardCount(), 6);
            return;
        }
    }

    FAIL();
}

TEST(ComplexScenariosTests, CompleteMatchEndingInHumanVictoryAndSupportingNewGameRestart) {
    for (int attempt = 0; attempt < 5000; ++attempt) {
        auto game = createMacaoGame();
        NiceMock<MockMacaoObserver> observer;
        bool humanWonNotified = false;
        int trackedSkips = 0;
        ON_CALL(observer, onGameOver(true)).WillByDefault([&humanWonNotified](bool) {
            humanWonNotified = true;
        });
        ON_CALL(observer, onSkipAccumulated(_)).WillByDefault([&trackedSkips](int s) {
            trackedSkips = s;
        });
        game->addObserver(observer);
        game->startGame();

        while (game->getPhase() == GamePhase::PlayerTurn) {
            std::optional<CardSuit> suitChoice;
            const int idx = chooseBestPlayableIndex(*game, trackedSkips, suitChoice);
            if (idx < 0) {
                break;
            }

            ASSERT_TRUE(game->playCard(idx, suitChoice));

            if (game->getPhase() == GamePhase::GameOver) {
                break;
            }

            if (game->getPlayerCardCount() == 1) {
                ASSERT_TRUE(game->callMacao());
            }

            advanceAllBotTurns(*game);
        }

        if (game->getPhase() == GamePhase::GameOver &&
            game->getPlayerCardCount() == 0) {
            EXPECT_TRUE(humanWonNotified);
            EXPECT_FALSE(game->playCard(0));
            EXPECT_FALSE(game->drawCard());
            EXPECT_FALSE(game->callMacao());

            game->startGame();
            EXPECT_EQ(game->getPhase(), GamePhase::PlayerTurn);
            EXPECT_EQ(game->getPlayerCardCount(), 5);
            EXPECT_EQ(game->getBotCardCount(), 5);
            return;
        }
    }

    FAIL();
}

TEST(ComplexScenariosTests, CompleteMatchEndingInBotVictoryAndDeckRecyclingUnderLongPlay) {
    bool observedBotVictory = false;
    bool observedDeckRecycleBeyondInitial52Cards = false;

    for (int attempt = 0; attempt < 2000 && (!observedBotVictory || !observedDeckRecycleBeyondInitial52Cards); ++attempt) {
        auto game = createMacaoGame();
        NiceMock<MockMacaoObserver> observer;
        bool botWonNotified = false;
        int totalCardsDrawnAfterDeal = 0;
        int trackedSkips = 0;

        ON_CALL(observer, onGameOver(false)).WillByDefault([&botWonNotified](bool) {
            botWonNotified = true;
        });
        ON_CALL(observer, onCardDrawn(_)).WillByDefault([&totalCardsDrawnAfterDeal](bool) {
            ++totalCardsDrawnAfterDeal;
        });
        ON_CALL(observer, onSkipAccumulated(_)).WillByDefault([&trackedSkips](int s) {
            trackedSkips = s;
        });

        game->addObserver(observer);
        game->startGame();

        int safetySteps = 0;
        while (game->getPhase() == GamePhase::PlayerTurn && safetySteps < 200) {
            ++safetySteps;

            if (!observedDeckRecycleBeyondInitial52Cards) {
                if (!game->drawCard()) {
                    std::optional<CardSuit> suitChoice;
                    const int idx = chooseBestPlayableIndex(*game, trackedSkips, suitChoice);
                    if (idx < 0) {
                        break;
                    }
                    ASSERT_TRUE(game->playCard(idx, suitChoice));
                    if (game->getPlayerCardCount() == 1) {
                        ASSERT_TRUE(game->callMacao());
                    }
                }
                advanceAllBotTurns(*game);

                if (game->getPhase() == GamePhase::PlayerTurn &&
                    game->getPlayerCardCount() > 5) {
                    std::optional<CardSuit> suitChoice;
                    const int idx = chooseBestPlayableIndex(*game, trackedSkips, suitChoice);
                    if (idx >= 0 && game->getPlayerCardCount() > 2) {
                        ASSERT_TRUE(game->playCard(idx, suitChoice));
                        advanceAllBotTurns(*game);
                    }
                }
            } else {
                if (!game->drawCard()) {
                    break;
                }
                advanceAllBotTurns(*game);
            }

            if (totalCardsDrawnAfterDeal > 42) {
                observedDeckRecycleBeyondInitial52Cards = true;
            }
        }

        if (game->getPhase() == GamePhase::GameOver &&
            game->getBotCardCount() == 0 &&
            botWonNotified) {
            observedBotVictory = true;
        }
    }

    EXPECT_TRUE(observedBotVictory);
    EXPECT_TRUE(observedDeckRecycleBeyondInitial52Cards);
}

TEST(ComplexScenariosTests, ExhaustedDeckAndNonRecyclableDiscardPileHandlesNulloptWithoutBlocking) {
    for (int attempt = 0; attempt < 500; ++attempt) {
        auto game = createMacaoGame();
        NiceMock<MockMacaoObserver> observer;
        int trackedSkips = 0;
        ON_CALL(observer, onSkipAccumulated(_)).WillByDefault([&trackedSkips](int s) {
            trackedSkips = s;
        });
        game->addObserver(observer);
        game->startGame();

        int safetyIterations = 0;
        while (game->getPhase() == GamePhase::PlayerTurn &&
               game->getPlayerCardCount() + game->getBotCardCount() < 51 &&
               safetyIterations < 120) {
            ++safetyIterations;
            if (!game->drawCard()) {
                break;
            }
            advanceAllBotTurns(*game);
        }

        if (game->getPhase() != GamePhase::PlayerTurn ||
            game->getPlayerCardCount() + game->getBotCardCount() != 51) {
            continue;
        }

        const int humanBefore = game->getPlayerCardCount();
        const int botBefore = game->getBotCardCount();

        if (trackedSkips == 0) {
            EXPECT_FALSE(game->drawCard());
            EXPECT_EQ(game->getPhase(), GamePhase::PlayerTurn);
            EXPECT_EQ(game->getPlayerCardCount(), humanBefore);
            EXPECT_EQ(game->getBotCardCount(), botBefore);
        }

        for (int i = 0; i < game->getPlayerCardCount(); ++i) {
            const Card c = game->getPlayerCard(i);
            if ((c.rank == CardRank::Two || c.rank == CardRank::Three) &&
                CardRules::canPlay(
                    c,
                    game->getTopDiscardCard(),
                    game->getPenaltyCards(),
                    game->getRequestedSuit(),
                    trackedSkips)) {
                ASSERT_TRUE(game->playCard(i));
                advanceAllBotTurns(*game);
                EXPECT_TRUE(
                    game->getPhase() == GamePhase::PlayerTurn ||
                    game->getPhase() == GamePhase::GameOver
                );
                break;
            }
        }

        return;
    }

    FAIL();
}
