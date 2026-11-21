#include "input_manager.hpp"
#include <SFML/Window/Mouse.hpp>

namespace macao::ui {

    UiAction InputManager::processEvent(
        const sf::Event& event,
        int& selectedCardIndex
    ) const noexcept {
        if (event.type == sf::Event::Closed) {
            return UiAction::CloseWindow;
        }

        if (event.type != sf::Event::MouseButtonPressed ||
            event.mouseButton.button != sf::Mouse::Left) {
            return UiAction::None;
        }

        const int x = event.mouseButton.x;
        const int y = event.mouseButton.y;

        if (y >= 400 && y <= 550) {
            selectedCardIndex = x / 100;
            return UiAction::PlaySelectedCard;
        }

        if (x >= 20 && x <= 150 && y >= 20 && y <= 70) {
            return UiAction::DrawCard;
        }

        if (x >= 170 && x <= 300 && y >= 20 && y <= 70) {
            return UiAction::CallMacao;
        }

        if (x >= 320 && x <= 420 && y >= 20 && y <= 70) {
            return UiAction::SelectHearts;
        }

        if (x >= 430 && x <= 530 && y >= 20 && y <= 70) {
            return UiAction::SelectDiamonds;
        }

        if (x >= 540 && x <= 640 && y >= 20 && y <= 70) {
            return UiAction::SelectClubs;
        }

        if (x >= 650 && x <= 750 && y >= 20 && y <= 70) {
            return UiAction::SelectSpades;
        }

        
        if (x >= 350 && x <= 550 && y >= 250 && y <= 330) {
            return UiAction::StartGame;
        }


        return UiAction::None;
    }

} // namespace macao::ui