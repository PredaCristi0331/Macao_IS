#include "renderer.hpp"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>

namespace macao::ui {

    void Renderer::render(
        sf::RenderWindow& window,
        const macao::IMacaoGame& game,
        const MacaoObserver& observer
    ) const {
        window.clear(sf::Color(30, 120, 70));

        drawPlayerCards(window, game);
        drawBotCards(window, game.getBotCardCount());
        drawTopCard(window, game);

        (void)observer;

        window.display();
    }

    void Renderer::drawPlayerCards(
        sf::RenderWindow& window,
        const macao::IMacaoGame& game
    ) const {
        for (int index = 0;
            index < game.getPlayerCardCount();
            ++index) {
            cardRenderer_.drawCard(
                window,
                game.getPlayerCard(index),
                20.0F + static_cast<float>(index * 95),
                420.0F
            );
        }
    }

    void Renderer::drawBotCards(
        sf::RenderWindow& window,
        int cardCount
    ) const {
        for (int index = 0; index < cardCount; ++index) {
            const macao::Card hiddenCard{
                macao::CardSuit::Hearts,
                macao::CardRank::Two
            };

            cardRenderer_.drawCard(
                window,
                hiddenCard,
                20.0F + static_cast<float>(index * 70),
                40.0F,
                true
            );
        }
    }

    void Renderer::drawTopCard(
        sf::RenderWindow& window,
        const macao::IMacaoGame& game
    ) const {
        cardRenderer_.drawCard(
            window,
            game.getTopDiscardCard(),
            400.0F,
            220.0F
        );
    }

} // namespace macao::ui
