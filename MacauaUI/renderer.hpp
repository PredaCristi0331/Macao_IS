#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>

#include "imacao_game.hpp"
#include "macao_observer.hpp"
#include "card_renderer.hpp"
#include <string>

namespace macao::ui {

    class Renderer {
    public:
        void render(
            sf::RenderWindow& window,
            const macao::IMacaoGame& game,
            const MacaoObserver& observer,
            int selectedCardIndex
        ) const;

        explicit Renderer(const std::string& fontPath);

    private:
        sf::Font font_;
        CardRenderer cardRenderer_;
        sf::Texture tableTexture_;
        bool tableLoaded_{ false };

        void drawBackground(sf::RenderWindow& window) const;

        void drawPlayerCards(
            sf::RenderWindow& window,
            const macao::IMacaoGame& game,
			int selectedCardIndex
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
        void drawObserverStatus(
            sf::RenderWindow& window,
            const MacaoObserver& observer
        ) const;
        void drawExitButton(sf::RenderWindow& window) const;
    };

} // namespace macao::ui