#pragma once

#include <SFML/Window/Event.hpp>
#include <SFML/System/Vector2.hpp>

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
        NewGame,
        CloseWindow
    };

    class InputManager {
    public:
        UiAction processEvent(
            const sf::Event& event,
            int& selectedCardIndex,
            int playerCardCount,
            int windowWidth,
            sf::Vector2i mousePosition
        ) const noexcept;
    };

} // namespace macao::ui