#pragma once

#include <optional>
#include <vector>


#include "card.hpp"

namespace macao {

    class Deck {
    public:
        Deck();

        void shuffle();
        std::optional<Card> draw();
        bool empty() const noexcept;
        int size() const noexcept;
        void addCards(std::vector<Card> cards);

    private:
        std::vector<Card> cards_;
    };

} // namespace macao