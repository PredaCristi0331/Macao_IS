#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowStyle.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/System/Clock.hpp>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include "imacao_game.hpp"
#include "input_manager.hpp"
#include "macao_observer.hpp"
#include "renderer.hpp"
#include "card_renderer.hpp"

#include <cstdlib>


int main() {



    const std::string fontPath = "Assets/fonts/arial.ttf";
    {
        std::ifstream fontCheck(fontPath, std::ios::binary);
        if (!fontCheck.good()) {

            // return 1;
        }
    }

    constexpr unsigned int logicalWidth = 900;
    constexpr unsigned int logicalHeight = 600;

    const sf::VideoMode desktopMode = sf::VideoMode::getDesktopMode();

    sf::RenderWindow window(
        desktopMode,
        "Macao",
        sf::Style::Fullscreen
    );

    window.setVerticalSyncEnabled(true);

    sf::View gameView(
        sf::FloatRect(
            0.0F,
            0.0F,
            static_cast<float>(logicalWidth),
            static_cast<float>(logicalHeight)
        )
    );

    
    const float targetAspect =
        static_cast<float>(logicalWidth) / logicalHeight;
    const float screenAspect =
        static_cast<float>(desktopMode.width) / desktopMode.height;

    sf::FloatRect viewport(0.0F, 0.0F, 1.0F, 1.0F);

    if (screenAspect > targetAspect) {
        viewport.width = targetAspect / screenAspect;
        viewport.left = (1.0F - viewport.width) / 2.0F;
    }
    else {
        viewport.height = screenAspect / targetAspect;
        viewport.top = (1.0F - viewport.height) / 2.0F;
    }

    gameView.setViewport(viewport);
    window.setView(gameView);

    auto game = macao::createMacaoGame();
    if (game == nullptr) {
        return 1;
    }

    macao::ui::MacaoObserver observer;
    macao::ui::InputManager inputManager;
    macao::ui::Renderer renderer(fontPath);

    game->addObserver(observer);

    int selectedCardIndex = -1;
    std::optional<macao::CardSuit> selectedSuit;

    while (window.isOpen()) {
        sf::Clock frameClock;
        const double deltaSeconds =
            static_cast<double>(frameClock.restart().asSeconds());

        game->update(deltaSeconds);

        sf::Event event{};

        while (window.pollEvent(event)) {
sf::Vector2i logicalMousePosition(-1, -1);

if (event.type == sf::Event::MouseButtonPressed) {
    const sf::Vector2f mappedPosition = window.mapPixelToCoords(
        sf::Vector2i(event.mouseButton.x, event.mouseButton.y),
        gameView
    );

    logicalMousePosition = sf::Vector2i(
        static_cast<int>(mappedPosition.x),
        static_cast<int>(mappedPosition.y)
    );
}

const auto action = inputManager.processEvent(
    event,
    selectedCardIndex,
    game->getPlayerCardCount(),
    900,
    logicalMousePosition
);

            switch (action) {
            case macao::ui::UiAction::CloseWindow:
                window.close();
                break;

            case macao::ui::UiAction::StartGame:
                if (game->getPhase() == macao::GamePhase::WaitingToStart) {
                    game->startGame();
                }
                break;

            case macao::ui::UiAction::SelectCard:
                // Cartea e selectată; click-ul nu o joacă încă.
                break;

            case macao::ui::UiAction::SelectHearts:
                selectedSuit = macao::CardSuit::Hearts;
                break;

            case macao::ui::UiAction::SelectDiamonds:
                selectedSuit = macao::CardSuit::Diamonds;
                break;

            case macao::ui::UiAction::SelectClubs:
                selectedSuit = macao::CardSuit::Clubs;
                break;

            case macao::ui::UiAction::SelectSpades:
                selectedSuit = macao::CardSuit::Spades;
                break;

            case macao::ui::UiAction::PlaySelectedCard:
                if (selectedCardIndex >= 0 &&
                    selectedCardIndex < game->getPlayerCardCount()) {
                    const macao::Card selectedCard =
                        game->getPlayerCard(selectedCardIndex);

                    if (selectedCard.rank != macao::CardRank::Ace ||
                        selectedSuit.has_value()) {
                        if (game->playCard(selectedCardIndex, selectedSuit)) {
                            selectedCardIndex = -1;
                            selectedSuit.reset();
                        }
                    }
                }
                break;

            case macao::ui::UiAction::DrawCard:
                game->drawCard();
                break;

            case macao::ui::UiAction::CallMacao:
                game->callMacao();
                break;

            case macao::ui::UiAction::None:
                break;
            }
        }

        renderer.render(window, *game, observer, selectedCardIndex);
    }

    game->removeObserver(observer);
    return 0;
}