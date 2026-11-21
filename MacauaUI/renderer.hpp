
#pragma once

#include <SFML/Graphics/RenderWindow.hpp>

#include "imacao_game.hpp"
#include "macao_observer.hpp"
#include "card_renderer.hpp"

namespace macao::ui {

    class Renderer {
    public:
        void render(
            sf::RenderWindow& window,
            const macao::IMacaoGame& game,
            const MacaoObserver& observer
        ) const;

    private:
        CardRenderer cardRenderer_;

        void drawPlayerCards(
            sf::RenderWindow& window,
            const macao::IMacaoGame& game
        ) const;

        void drawBotCards(
            sf::RenderWindow& window,
            int cardCount
        ) const;

        void drawTopCard(
            sf::RenderWindow& window,
            const macao::IMacaoGame& game
        ) const;

        void drawButtons(sf::RenderWindow& window) const;
        void drawStartScreen(sf::RenderWindow& window) const;
    };

} // namespace macao::ui
