#pragma once

#include <optional>
#include <vector>

#include "card.hpp"


namespace macao {

    class DiscardPile {
    public:
        void place(Card card);

        const Card& top() const;
        bool empty() const noexcept;
        int size() const noexcept;
        std::vector<Card> takeAllExceptTop();
    private:
        std::vector<Card> cards_;
    };

} // namespace macao