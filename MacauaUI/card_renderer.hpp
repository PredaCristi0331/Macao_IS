#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <memory>
#include <string>
#include <unordered_map>

#include "card.hpp"

namespace macao::ui {

    class CardRenderer {
    public:
        CardRenderer() = default;
        explicit CardRenderer(const std::string& /*fontPath*/) {}

        void drawCard(
            sf::RenderWindow& window,
            const macao::Card& card,
            float x,
            float y,
            bool hidden = false,
            bool selected=false
        ) const;

    private:
        mutable std::unordered_map<std::string, std::unique_ptr<sf::Texture>> textureCache_;
        mutable sf::Texture backTexture_;
        mutable bool backChecked_ = false;
        mutable bool backLoaded_ = false;

        static std::string rankFileName(macao::CardRank rank);
        static std::string suitFileName(macao::CardSuit suit);

        const sf::Texture* getCardTexture(const macao::Card& card) const;
        const sf::Texture* getBackTexture() const;
    };

} // namespace macao::ui