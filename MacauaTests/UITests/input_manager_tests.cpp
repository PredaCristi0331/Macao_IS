#include <gtest/gtest.h>

#include "input_manager.hpp"

using namespace macao::ui;

namespace {

sf::Event makeLeftClickEvent() {
    sf::Event event{};
    event.type = sf::Event::MouseButtonPressed;
    event.mouseButton.button = sf::Mouse::Left;
    return event;
}

}

TEST(InputManagerUiTests, HandlesWindowCloseEventAndExitButton) {
    InputManager input;
    int selected = -1;

    sf::Event closeEvent{};
    closeEvent.type = sf::Event::Closed;
    EXPECT_EQ(
        input.processEvent(closeEvent, selected, 5, 900, {0, 0}),
        UiAction::CloseWindow
    );

    const sf::Event click = makeLeftClickEvent();
    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {850, 30}),
        UiAction::CloseWindow
    );
}

TEST(InputManagerUiTests, IgnoresRightClickAndEmptyTableClicks) {
    InputManager input;
    int selected = -1;

    sf::Event rightClick{};
    rightClick.type = sf::Event::MouseButtonPressed;
    rightClick.mouseButton.button = sf::Mouse::Right;

    EXPECT_EQ(
        input.processEvent(rightClick, selected, 5, 900, {400, 280}),
        UiAction::None
    );

    const sf::Event leftClick = makeLeftClickEvent();
    EXPECT_EQ(
        input.processEvent(leftClick, selected, 5, 900, {100, 200}),
        UiAction::None
    );
}

TEST(InputManagerUiTests, MapsPrimaryAndNewGameButtonsToExpectedActions) {
    InputManager input;
    int selected = -1;
    const sf::Event click = makeLeftClickEvent();

    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {400, 280}),
        UiAction::StartGame
    );
    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {60, 30}),
        UiAction::PlaySelectedCard
    );
    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {180, 30}),
        UiAction::DrawCard
    );
    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {300, 30}),
        UiAction::CallMacao
    );
    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {780, 80}),
        UiAction::NewGame
    );
}

TEST(InputManagerUiTests, MapsSuitButtonsToSuitSelectionActions) {
    InputManager input;
    int selected = -1;
    const sf::Event click = makeLeftClickEvent();

    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {420, 30}),
        UiAction::SelectHearts
    );
    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {530, 30}),
        UiAction::SelectDiamonds
    );
    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {640, 30}),
        UiAction::SelectClubs
    );
    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {750, 30}),
        UiAction::SelectSpades
    );
}

TEST(InputManagerUiTests, SelectsClickedCardIndexFromPlayerHand) {
    InputManager input;
    int selected = -1;
    const sf::Event click = makeLeftClickEvent();

    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {240, 500}),
        UiAction::SelectCard
    );
    EXPECT_EQ(selected, 0);

    EXPECT_EQ(
        input.processEvent(click, selected, 5, 900, {630, 500}),
        UiAction::SelectCard
    );
    EXPECT_EQ(selected, 4);
}

TEST(InputManagerUiTests, ReturnsNoneWhenClickingCardAreaWithEmptyHand) {
    InputManager input;
    int selected = -1;
    const sf::Event click = makeLeftClickEvent();

    EXPECT_EQ(
        input.processEvent(click, selected, 0, 900, {450, 500}),
        UiAction::None
    );
    EXPECT_EQ(selected, -1);
}
