#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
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

    sf::RenderWindow window(
        sf::VideoMode(900, 600),
        "Macao"
    );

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
        sf::Event event{};

        while (window.pollEvent(event)) {
            const auto action = inputManager.processEvent(event, selectedCardIndex);

            switch (action) {
            case macao::ui::UiAction::CloseWindow:
                window.close();
                break;

            case macao::ui::UiAction::StartGame:
                if (game->getPhase() == macao::GamePhase::WaitingToStart) {
                    game->startGame();
                }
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
                if (selectedCardIndex >= 0) {
                    game->playCard(selectedCardIndex, selectedSuit);
                    selectedSuit.reset();
                    selectedCardIndex = -1;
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

        renderer.render(window, *game, observer);
    }

    game->removeObserver(observer);
    return 0;
}