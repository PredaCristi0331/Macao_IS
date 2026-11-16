#include "macao_renderer.hpp"
#include "card_text.hpp" 
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <stdexcept>

namespace macao::ui {

    MacaoRenderer::MacaoRenderer() {
        if (!font_.loadFromFile("Assets/fonts/arial.ttf")) {
            throw std::runtime_error("Fontul nu a putut fi incarcat.");
        }
    }

    void MacaoRenderer::render(
        sf::RenderWindow& window,
        const MacaoUiObserver& observer,
        const macao::IMacaoGame& game
    ) const {
        window.clear(sf::Color(30, 120, 70));

        drawButtons(window);
        drawPlayerCards(window, game);
        drawBotCards(window, game.getBotCardCount());
        drawDiscardedCard(window, game.getTopDiscardCard());

        sf::Text message;
        message.setFont(font_);
        message.setString(observer.lastMessage());
        message.setCharacterSize(20);
        message.setFillColor(sf::Color::White);
        message.setPosition(20.0F, 90.0F);
        window.draw(message);

        window.display();
    }

    void MacaoRenderer::drawButtons(
        sf::RenderWindow& window
    ) const {
        sf::RectangleShape drawButton({ 130.0F, 50.0F });
        drawButton.setPosition(20.0F, 20.0F);
        drawButton.setFillColor(sf::Color(70, 70, 170));
        window.draw(drawButton);

        sf::RectangleShape macaoButton({ 130.0F, 50.0F });
        macaoButton.setPosition(170.0F, 20.0F);
        macaoButton.setFillColor(sf::Color(170, 70, 70));
        window.draw(macaoButton);
    }

    void MacaoRenderer::drawPlayerCards(
        sf::RenderWindow& window,
        const macao::IMacaoGame& game
    ) const {
        for (int index = 0; index < game.getPlayerCardCount(); ++index) {
            drawCard(
                window,
                game.getPlayerCard(index),
                20.0F + static_cast<float>(index * 100),
                400.0F
            );
        }
    }

    void MacaoRenderer::drawBotCards(
        sf::RenderWindow& window,
        int cardCount
    ) const {
        for (int index = 0; index < cardCount; ++index) {
            sf::RectangleShape card({ 60.0F, 80.0F });
            card.setPosition(
                30.0F + static_cast<float>(index * 70),
                120.0F
            );
            card.setFillColor(sf::Color(45, 45, 120));
            window.draw(card);
        }
    }

    void MacaoRenderer::drawDiscardedCard(
        sf::RenderWindow& window,
        const macao::Card& card
    ) const {
        drawCard(window, card, 400.0F, 220.0F);
    }

    void MacaoRenderer::drawCard(
        sf::RenderWindow& window,
        const macao::Card& card,
        float x,
        float y
    ) const {
        sf::RectangleShape cardShape({ 80.0F, 120.0F });
        cardShape.setPosition(x, y);
        cardShape.setFillColor(sf::Color::White);
        cardShape.setOutlineColor(sf::Color::Black);
        cardShape.setOutlineThickness(2.0F);

        if (card.suit == macao::CardSuit::Hearts ||
            card.suit == macao::CardSuit::Diamonds) {
            cardShape.setOutlineColor(sf::Color::Red);
        }

        sf::Text cardText;
        cardText.setFont(font_);
        cardText.setString(getCardText(card));
        cardText.setCharacterSize(24);
        cardText.setFillColor(sf::Color::Black);
        cardText.setPosition(x + 10.0F, y + 10.0F);

        window.draw(cardShape);
        window.draw(cardText);
    }

} // namespace macao::ui