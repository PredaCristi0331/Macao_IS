#include "input_manager.hpp"

#include <SFML/Window/Mouse.hpp>

#include <algorithm>

namespace macao::ui {
    namespace {

        constexpr int ButtonY = 15;
        constexpr int ButtonHeight = 42;

        bool contains(
            int x,
            int y,
            int left,
            int top,
            int width,
            int height
        ) noexcept {
            return x >= left && x < left + width &&
                y >= top && y < top + height;
        }

    } // namespace

    UiAction InputManager::processEvent(
        const sf::Event& event,
        int& selectedCardIndex,
        int playerCardCount,
        int windowWidth,
        sf::Vector2i mousePosition
    ) const noexcept {
        if (event.type == sf::Event::Closed) {
            return UiAction::CloseWindow;
        }

        if (event.type != sf::Event::MouseButtonPressed ||
            event.mouseButton.button != sf::Mouse::Left) {
            return UiAction::None;
        }

        const int x = mousePosition.x;
        const int y = mousePosition.y;

        // Butonul Start din ecranul de început.
        if (contains(x, y, 350, 250, 200, 80)) {
            return UiAction::StartGame;
        }

        // Butoanele de joc — trebuie să corespundă cu renderer.cpp.
        if (contains(x, y, 20, ButtonY, 110, ButtonHeight)) {
            return UiAction::PlaySelectedCard;
        }

        if (contains(x, y, 140, ButtonY, 110, ButtonHeight)) {
            return UiAction::DrawCard;
        }

        if (contains(x, y, 260, ButtonY, 110, ButtonHeight)) {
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
        if (x >= 830 && x < 895 && y >= 15 && y < 57) {
            return UiAction::CloseWindow;
        }
        if (contains(x, y, 720, 65, 160, 42)) {
            return UiAction::NewGame;
        }

        // Selectează cartea; nu o juca până la apăsarea butonului „Joacă”.
        constexpr int CardWidth = 80;
        constexpr int CardTop = 460;
        constexpr int CardHeight = 120;
        constexpr int CardMargin = 20;
        constexpr int MaxCardSpacing = 95;

        if (y < CardTop || y >= CardTop + CardHeight ||
            playerCardCount <= 0) {
            return UiAction::None;
        }

        int spacing = 0;
        if (playerCardCount > 1) {
            const int available =
                (windowWidth - 2 * CardMargin - CardWidth) /
                (playerCardCount - 1);

            spacing = std::max(0, std::min(MaxCardSpacing, available));
        }

        const int totalWidth =
            CardWidth + (playerCardCount - 1) * spacing;
        const int startX = std::max(0, (windowWidth - totalWidth) / 2);

        // Inversăm ordinea pentru ca o carte desenată deasupra să fie selectată prima.
        for (int index = playerCardCount - 1; index >= 0; --index) {
            const int cardX = startX + index * spacing;

            if (x >= cardX && x < cardX + CardWidth) {
                selectedCardIndex = index;
                return UiAction::SelectCard;
            }
        }

        return UiAction::None;
    }

} // namespace macao::ui