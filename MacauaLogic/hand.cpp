#include "hand.hpp"

#include <stdexcept>
#include"pch.h"

namespace macao {

    void Hand::add(Card card) {
        cards_.push_back(card);
    }

    bool Hand::removeAt(int index) {
        if (!contains(index)) {
            return false;
        }

        cards_.erase(cards_.begin() + index);
        return true;
    }

    bool Hand::contains(int index) const noexcept {
        return index >= 0 &&
            index < static_cast<int>(cards_.size());
    }

    const Card& Hand::at(int index) const {
        if (!contains(index)) {
            throw std::out_of_range("Invalid card index");
        }

        return cards_.at(index);
    }

    int Hand::size() const noexcept {
        return static_cast<int>(cards_.size());
    }

} // namespace macao