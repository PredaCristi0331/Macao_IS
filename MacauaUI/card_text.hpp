#pragma once

#include <string>
#include "card.hpp"

namespace macao::ui {

	std::string getCardRankText(macao::CardRank rank);
	std::string getCardSuitText(macao::CardSuit suit);
	std::string getCardText(const macao::Card& card);

} // namespace macao::ui