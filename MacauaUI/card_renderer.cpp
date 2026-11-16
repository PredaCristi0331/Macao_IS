
#include "card_renderer.hpp"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>

namespace macao::ui {

    void CardRenderer::drawCard(
        sf::RenderWindow& window,
        const macao::Card& card,
        float x,
        float y,
        bool hidden
    ) const {
        sf::RectangleShape cardShape({
            80.0F,
            120.0F
            });

        cardShape.setPosition(x, y);
        cardShape.setOutlineThickness(2.0F);
        cardShape.setOutlineColor(sf::Color::Black);

        if (hidden) {
            cardShape.setFillColor(sf::Color(45, 45, 130));
        }
        else {
            cardShape.setFillColor(sf::Color::White);

            if (card.suit == macao::CardSuit::Hearts ||
                card.suit == macao::CardSuit::Diamonds) {
                cardShape.setOutlineColor(sf::Color::Red);
            }
        }

        window.draw(cardShape);
    }

} // namespace macao::ui
