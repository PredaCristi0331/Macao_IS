#pragma once

#include <stdexcept>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Font.hpp>
#include "macao_ui_observer.hpp"
#include "imacao_game.hpp"

namespace macao::ui {

    class MacaoRenderer {
    public:
        MacaoRenderer();

        void render(
            sf::RenderWindow& window,
            const MacaoUiObserver& observer,
            const macao::IMacaoGame& game
        ) const;

    private:
        void drawButtons(sf::RenderWindow& window) const;

        void drawPlayerCards(
            sf::RenderWindow& window,
            const macao::IMacaoGame& game
        ) const;

        void drawBotCards(
            sf::RenderWindow& window,
            int cardCount
        ) const;

        void drawDiscardedCard(
            sf::RenderWindow& window,
            const macao::Card& card
        ) const;

        void drawCard(
            sf::RenderWindow& window,
            const macao::Card& card,
            float x,
            float y
        ) const;

        sf::Font font_;
    };

} // namespace macao::ui