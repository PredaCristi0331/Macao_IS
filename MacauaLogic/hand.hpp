#pragma once

#include <vector>

#include "card.hpp"


namespace macao {

    class Hand {
    public:
        void add(Card card);
        bool removeAt(int index);
        bool contains(int index) const noexcept;

        const Card& at(int index) const;
        int size() const noexcept;

    private:
        std::vector<Card> cards_;
    };

} // namespace macao