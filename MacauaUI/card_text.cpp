#include "card_text.hpp"

namespace macao::ui {

    std::string getCardRankText(macao::CardRank rank) {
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
        case macao::CardRank::Jack:  return "J";
        case macao::CardRank::Queen: return "Q";
        case macao::CardRank::King:  return "K";
        case macao::CardRank::Ace:   return "A";
        }

        return "?";
    }

    std::string getCardSuitText(macao::CardSuit suit) {
        switch (suit) {
        case macao::CardSuit::Hearts:   return "H";
        case macao::CardSuit::Diamonds: return "D";
        case macao::CardSuit::Clubs:    return "C";
        case macao::CardSuit::Spades:   return "S";
        }

        return "?";
    }

    std::string getCardText(const macao::Card& card) {
        return getCardRankText(card.rank) + getCardSuitText(card.suit);
    }

} // namespace macao::ui