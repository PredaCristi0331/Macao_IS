#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <optional>
#include "imacao_game.hpp"     
#include "input_manager.hpp"             
#include "macao_ui_observer.hpp"         
#include "macao_renderer.hpp"   

int main() {
    sf::RenderWindow window(
        sf::VideoMode(900, 600),
        "Macao"
    );

    auto game = macao::createMacaoGame();

    if (game == nullptr) {
        return 1;
    }

    macao::ui::MacaoUiObserver observer;
    macao::ui::InputManager inputManager;
    macao::ui::MacaoRenderer renderer;

    game->addObserver(observer);
    game->startGame();

    int selectedCardIndex = -1;
    std::optional<macao::CardSuit> selectedSuit;

    while (window.isOpen()) {
        sf::Event event{};

        while (window.pollEvent(event)) {
            const auto action =
                inputManager.processEvent(
                    event,
                    selectedCardIndex
                );

            switch (action) {
            case macao::ui::UiAction::CloseWindow:
                window.close();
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

        renderer.render(
            window,
            observer,
            *game
        );

    }

    game->removeObserver(observer);
    return 0;
}