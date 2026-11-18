#include "discard_pile.hpp"

#include <stdexcept>
#include"pch.h"

namespace macao {

    void DiscardPile::place(Card card) {
        cards_.push_back(card);
    }

    const Card& DiscardPile::top() const {
        if (cards_.empty()) {
            throw std::logic_error("Discard pile is empty");
        }

        return cards_.back();
    }

    bool DiscardPile::empty() const noexcept {
        return cards_.empty();
    }

    int DiscardPile::size() const noexcept {
        return static_cast<int>(cards_.size());
    }

    std::vector<Card> DiscardPile::takeAllExceptTop() {
        if (cards_.size() <= 1) {
            return {};
        }

        std::vector<Card> cardsToRecycle(
            cards_.begin(),
            cards_.end() - 1
        );

        cards_.erase(
            cards_.begin(),
            cards_.end() - 1
        );

        return cardsToRecycle;
    }

} // namespace macao