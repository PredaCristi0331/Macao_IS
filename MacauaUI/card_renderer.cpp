#include "card_renderer.hpp"

#include <SFML/Graphics/Sprite.hpp>
#include<SFML/Graphics/RectangleShape.hpp>
#include <stdexcept>

namespace macao::ui {

    std::string CardRenderer::rankFileName(macao::CardRank rank) {
        switch (rank) {
        case macao::CardRank::Two:   return "2";
        case macao::CardRank::Three: return "3";
        case macao::CardRank::Four:  return "4";
        case macao::CardRank::Five:  return "5";
        case macao::CardRank::Six:   return "6";
        case macao::CardRank::Seven: return "7";
        case macao::CardRank::Eight: return "8";
        case macao::CardRank::Nine:  return "9";
        case macao::CardRank::Ten:   return "10";
        case macao::CardRank::Jack:  return "j";
        case macao::CardRank::Queen: return "q";
        case macao::CardRank::King:  return "k";
        case macao::CardRank::Ace:   return "a";
        }

        return "unknown";
    }

    std::string CardRenderer::suitFileName(macao::CardSuit suit) {
        switch (suit) {
        case macao::CardSuit::Hearts:   return "hearts";
        case macao::CardSuit::Diamonds: return "diamonds";
        case macao::CardSuit::Clubs:    return "clubs";
        case macao::CardSuit::Spades:   return "spades";
        }

        return "unknown";
    }

    const sf::Texture* CardRenderer::getCardTexture(const macao::Card& card) const {
        const std::string key = suitFileName(card.suit) + "_" + rankFileName(card.rank);
        const auto it = textureCache_.find(key);
        if (it != textureCache_.end()) {
            return it->second.get();
        }

        const std::string path = "Assets/textures/cards/" + key + ".png";
        auto tex = std::make_unique<sf::Texture>();
        if (!tex->loadFromFile(path)) {
            throw std::runtime_error("Nu s-a putut incarca textura cartii: " + path);
        }

        tex->setSmooth(true);
        const sf::Texture* ptr = tex.get();
        textureCache_[key] = std::move(tex);
        return ptr;
    }

    const sf::Texture* CardRenderer::getBackTexture() const {
        if (!backChecked_) {
            backChecked_ = true;
            const std::string path = "Assets/textures/card_back.png";
            backLoaded_ = backTexture_.loadFromFile(path);
            if (!backLoaded_) {
                throw std::runtime_error("Nu s-a putut incarca textura spatelui cartii: " + path);
            }
            backTexture_.setSmooth(true);
        }
        return &backTexture_;
    }

    void CardRenderer::drawCard(
        sf::RenderWindow& window,
        const macao::Card& card,
        float x,
        float y,
        bool hidden,
        bool selected
    ) const {
        constexpr float targetWidth = 80.0F;
        constexpr float targetHeight = 120.0F;

        const sf::Texture* tex = hidden ? getBackTexture() : getCardTexture(card);
        if (tex == nullptr || tex->getSize().x == 0 || tex->getSize().y == 0) {
            return;
        }

        sf::Sprite sprite(*tex);
        sprite.setPosition(x, y);
        sprite.setScale(
            targetWidth / static_cast<float>(tex->getSize().x),
            targetHeight / static_cast<float>(tex->getSize().y)
        );
        sf::RectangleShape cardShape({ targetWidth, targetHeight });
        cardShape.setPosition(x, y);
        cardShape.setFillColor(sf::Color::Transparent);
        cardShape.setOutlineColor(
            selected ? sf::Color::Yellow : sf::Color::Black
        );
        cardShape.setOutlineThickness(selected ? 5.0F : 2.0F);
        window.draw(sprite);
		window.draw(cardShape);
    }

} // namespace macao::ui