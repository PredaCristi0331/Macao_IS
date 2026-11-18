#pragma once

namespace macao {

    enum class CardSuit {
        Hearts,
        Diamonds,
        Clubs,
        Spades
    };

    enum class CardRank {
        Two = 2,
        Three,
        Four,
        Five,
        Six,
        Seven,
        Eight,
        Nine,
        Ten,
        Jack,
        Queen,
        King,
        Ace
    };

    enum class GamePhase {
        WaitingToStart,
        PlayerTurn,
        BotTurn,
        GameOver
    };

    enum class GameEventType {
        GameStarted,
        CardPlayed,
        CardDrawn,
        TurnChanged,
        PenaltyAccumulated,
        MacaoCalled,
        GameOver
    };

} // namespace macao