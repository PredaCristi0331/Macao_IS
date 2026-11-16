#pragma once

#include <SFML/Graphics/RenderWindow.hpp>

#include "card.hpp"

namespace macao::ui {

    class CardRenderer {
    public:
        void drawCard(
            sf::RenderWindow& window,
            const macao::Card& card,
            float x,
            float y,
            bool hidden = false
        ) const;
    };

} // namespace macao::ui
