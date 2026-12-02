#pragma once

#include <SFML/Window/Event.hpp>

namespace macao::ui {

    enum class UiAction {
        None,
        StartGame,
        SelectCard,
        PlaySelectedCard,
        DrawCard,
        CallMacao,
        SelectHearts,
        SelectDiamonds,
        SelectClubs,
        SelectSpades,
        CloseWindow
    };

    class InputManager {
    public:
        UiAction processEvent(
            const sf::Event& event,
            int& selectedCardIndex,
            int playerCardCount,
            int windowWidth
        ) const noexcept;
    };

} // namespace macao::ui