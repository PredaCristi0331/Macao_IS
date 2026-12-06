#include "renderer.hpp"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>

#include <algorithm>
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
        const MacaoObserver& observer,
        int selectedCardIndex
    ) const {
        drawBackground(window);
        drawExitButton(window);

        if (game.getPhase() == macao::GamePhase::WaitingToStart) {
            drawStartScreen(window);
            window.display();
            return;
        }

        drawButtons(window);
        drawPlayerCards(window, game, selectedCardIndex);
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

        sf::RectangleShape statusBackground({ 480.0F, 32.0F });
        statusBackground.setPosition(20.0F, 65.0F);
        statusBackground.setFillColor(sf::Color(20, 45, 35, 230));
        window.draw(statusBackground);

        sf::Text statusText;
        statusText.setFont(font_);
        statusText.setCharacterSize(16);
        statusText.setFillColor(sf::Color::White);
        statusText.setPosition(30.0F, 70.0F);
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

        sf::Text startText;
        startText.setFont(font_);
        startText.setString("START");
        startText.setCharacterSize(28);
        startText.setFillColor(sf::Color::White);
        startText.setPosition(405.0F, 270.0F);
        window.draw(startText);
    }

    void Renderer::drawPlayerCards(
        sf::RenderWindow& window,
        const macao::IMacaoGame& game,
        int selectedCardIndex
    ) const {
        const int count = game.getPlayerCardCount();
        if (count <= 0) {
            return;
        }

        constexpr float cardWidth = 80.0F;
        constexpr float margin = 20.0F;
        constexpr float maxSpacing = 95.0F;
        constexpr float logicalWidth = 900.0F;

        const float spacing = count > 1
            ? std::min(
                maxSpacing,
                (logicalWidth - 2.0F * margin - cardWidth) /
                static_cast<float>(count - 1)
            )
            : 0.0F;

        const float totalWidth =
            cardWidth + static_cast<float>(count - 1) * spacing;
        const float startX = (logicalWidth - totalWidth) / 2.0F;

        for (int index = 0; index < count; ++index) {
            cardRenderer_.drawCard(
                window,
                game.getPlayerCard(index),
                startX + static_cast<float>(index) * spacing,
                460.0F,
                false,
                index == selectedCardIndex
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
                20.0F + static_cast<float>(index * 55),
                112.0F,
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
            240.0F
        );
    }

    void Renderer::drawButtons(sf::RenderWindow& window) const {
        const auto drawButton = [this, &window](
            float x,
            float y,
            float width,
            const std::string& label,
            sf::Color color
            ) {
                sf::RectangleShape button({ width, 42.0F });
                button.setPosition(x, y);
                button.setFillColor(color);
                button.setOutlineColor(sf::Color::White);
                button.setOutlineThickness(1.0F);
                window.draw(button);

                sf::Text text;
                text.setFont(font_);
                text.setString(label);
                text.setCharacterSize(14);
                text.setFillColor(sf::Color::White);

                const sf::FloatRect bounds = text.getLocalBounds();
                text.setPosition(
                    x + (width - bounds.width) / 2.0F - bounds.left,
                    y + (42.0F - bounds.height) / 2.0F - bounds.top
                );

                window.draw(text);
            };

        drawButton(20.0F, 15.0F, 110.0F, "JOACA", sf::Color(50, 90, 180));
        drawButton(140.0F, 15.0F, 110.0F, "TRAGE", sf::Color(50, 90, 180));
        drawButton(260.0F, 15.0F, 110.0F, "MACAO", sf::Color(170, 70, 70));

        drawButton(390.0F, 15.0F, 100.0F, "INIMA", sf::Color(190, 40, 50));
        drawButton(500.0F, 15.0F, 100.0F, "ROMB", sf::Color(220, 110, 20));
        drawButton(610.0F, 15.0F, 100.0F, "TREFLA", sf::Color(20, 20, 20));
        drawButton(720.0F, 15.0F, 100.0F, "PICA", sf::Color(80, 80, 80));
        drawButton(720.0F, 65.0F, 160.0F, "JOC NOU", sf::Color(40, 120, 80));
    }

    void Renderer::drawExitButton(sf::RenderWindow& window) const {
        sf::RectangleShape button({ 65.0F, 42.0F });
        button.setPosition(830.0F, 15.0F);
        button.setFillColor(sf::Color(150, 40, 40));
        button.setOutlineColor(sf::Color::White);
        button.setOutlineThickness(1.0F);
        window.draw(button);

        sf::Text label;
        label.setFont(font_);
        label.setString("IESIRE");
        label.setCharacterSize(13);
        label.setFillColor(sf::Color::White);
        label.setPosition(836.0F, 27.0F);
        window.draw(label);
    }

} // namespace macao::ui