#include "deck.hpp"

#include <algorithm>
#include <random>

#include"pch.h"
namespace macao {

    Deck::Deck() {
        for (int suit = 0; suit < 4; ++suit) {
            for (int rank = 2; rank <= 14; ++rank) {
                cards_.push_back({
                    static_cast<CardSuit>(suit),
                    static_cast<CardRank>(rank)
                    });
            }
        }
    }

    void Deck::shuffle() {
        static std::random_device randomDevice;
        static std::mt19937 generator(randomDevice());

        std::shuffle(cards_.begin(), cards_.end(), generator);
    }

    std::optional<Card> Deck::draw() {
        if (cards_.empty()) {
            return std::nullopt;
        }

        const Card card = cards_.back();
        cards_.pop_back();

        return card;
    }

    bool Deck::empty() const noexcept {
        return cards_.empty();
    }

    int Deck::size() const noexcept {
        return static_cast<int>(cards_.size());
    }

    void Deck::addCards(std::vector<Card> cards) {
        cards_.insert(
            cards_.end(),
            cards.begin(),
            cards.end()
        );
    }
} // namespace macao