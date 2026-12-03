#include "special_card_rules.hpp"

namespace macao {

    bool SpecialCardRules::isPenaltyCard(const Card& card) noexcept {
        return card.rank == CardRank::Two ||
            card.rank == CardRank::Three;
    }

    bool SpecialCardRules::isSkipCard(const Card& card) noexcept {
        return card.rank == CardRank::Four ||
            card.rank == CardRank::Seven;
    }

    bool SpecialCardRules::isSuitChangingCard(const Card& card) noexcept {
        return card.rank == CardRank::Ace;
    }

    int SpecialCardRules::penaltyValue(const Card& card) noexcept {
        switch (card.rank) {
        case CardRank::Two:
            return 2;

        case CardRank::Three:
            return 3;

        default:
            return 0;
        }
    }

} // namespace macao