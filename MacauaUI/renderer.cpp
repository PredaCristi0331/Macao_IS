#include "renderer.hpp"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>

#include <stdexcept>
#include <string>

namespace macao::ui {

    Renderer::Renderer(const std::string& fontPath)
        : cardRenderer_(fontPath) {
        if (!font_.loadFromFile(fontPath)) {
            throw std::runtime_error(
                "Nu s-a putut incarca fontul: " + fontPath
            );
        }

        tableLoaded_ = tableTexture_.loadFromFile("Assets/textures/table.png");
        if (tableLoaded_) {
            tableTexture_.setSmooth(true);
        }
    }

    void Renderer::drawBackground(sf::RenderWindow& window) const {
        window.clear(sf::Color(30, 120, 70));

        if (!tableLoaded_ || tableTexture_.getSize().x == 0 || tableTexture_.getSize().y == 0) {
            return;
        }

        sf::Sprite bgSprite(tableTexture_);
        const auto winSize = window.getSize();
        bgSprite.setScale(
            (static_cast<float>(winSize.x) / static_cast<float>(tableTexture_.getSize().x)) * 0.95F,
            (static_cast<float>(winSize.y) / static_cast<float>(tableTexture_.getSize().y)) * 0.95F
        );
        window.draw(bgSprite);
    }

    void Renderer::render(
        sf::RenderWindow& window,
        const macao::IMacaoGame& game,
        const MacaoObserver& observer
    ) const {
        drawBackground(window);

        if (game.getPhase() == macao::GamePhase::WaitingToStart) {
            drawStartScreen(window);
            window.display();
            return;
        }

        drawButtons(window);
        drawPlayerCards(window, game);
        drawBotCards(window, game.getBotCardCount());
        drawTopCard(window, game);
        drawObserverStatus(window, observer);

        window.display();
    }

    void Renderer::drawObserverStatus(
        sf::RenderWindow& window,
        const MacaoObserver& observer
    ) const {
        std::string info = observer.message();
        if (observer.penaltyCards() > 0) {
            if (!info.empty()) {
                info += " | ";
            }
            info += "Penalizare: +" + std::to_string(observer.penaltyCards());
        }

        if (info.empty()) {
            return;
        }

        sf::Text statusText;
        statusText.setFont(font_);
        statusText.setCharacterSize(18);
        statusText.setFillColor(sf::Color::Yellow);
        statusText.setPosition(20.0F, 180.0F);
        statusText.setString(info);
        window.draw(statusText);
    }

    void Renderer::drawStartScreen(sf::RenderWindow& window) const {
        sf::RectangleShape playBtn({ 200.0F, 80.0F });
        playBtn.setPosition(350.0F, 250.0F);
        playBtn.setFillColor(sf::Color(40, 160, 80));
        playBtn.setOutlineThickness(3.0F);
        playBtn.setOutlineColor(sf::Color::White);

        window.draw(playBtn);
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

    void Renderer::drawButtons(sf::RenderWindow& window) const {
        // 1. Buton Trage (Albastru)
        sf::RectangleShape drawBtn({ 130.0F, 50.0F });
        drawBtn.setPosition(20.0F, 20.0F);
        drawBtn.setFillColor(sf::Color(70, 70, 170));
        window.draw(drawBtn);

        // 2. Buton Macao (Roșu)
        sf::RectangleShape macaoBtn({ 130.0F, 50.0F });
        macaoBtn.setPosition(170.0F, 20.0F);
        macaoBtn.setFillColor(sf::Color(170, 70, 70));
        window.draw(macaoBtn);

        // 3. Butoane Schimbare Semn pentru As (CUPĂ, ROMB, TREFLĂ, PIKĂ)
        const sf::Color suitColors[4] = {
            sf::Color(220, 20, 60),   // Hearts (Roșu aprins)
            sf::Color(255, 140, 0),  // Diamonds (Portocaliu)
            sf::Color(20, 20, 20),   // Clubs (Negru)
            sf::Color(80, 80, 80)    // Spades (Gri închis)
        };

        const float suitPositionsX[4] = { 320.0F, 430.0F, 540.0F, 650.0F };

        for (int i = 0; i < 4; ++i) {
            sf::RectangleShape suitBtn({ 100.0F, 50.0F });
            suitBtn.setPosition(suitPositionsX[i], 20.0F);
            suitBtn.setFillColor(suitColors[i]);
            window.draw(suitBtn);
        }
    }

} // namespace macao::ui