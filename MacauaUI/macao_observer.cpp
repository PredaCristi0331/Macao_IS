#include "macao_observer.hpp"

namespace macao::ui {

    void MacaoObserver::onCardPlayed(
        const macao::Card&,
        bool playedByHuman
    ) {
        message_ = playedByHuman
            ? "Ai jucat o carte."
            : "Botul a jucat o carte.";
    }

    void MacaoObserver::onCardDrawn(bool drawnByHuman) {
        message_ = drawnByHuman
            ? "Ai tras o carte."
            : "Botul a tras o carte.";
    }

    void MacaoObserver::onTurnChanged(macao::GamePhase phase) {
        switch (phase) {
        case macao::GamePhase::PlayerTurn:
            message_ = "Este randul tau.";
            break;

        case macao::GamePhase::BotTurn:
            message_ = "Este randul botului.";
            break;

        case macao::GamePhase::GameOver:
            message_ = "Jocul s-a terminat.";
            break;

        default:
            message_ = "Jocul asteapta pornirea.";
            break;
        }
    }

    void MacaoObserver::onPenaltyAccumulated(int cardsToDraw) {
        penaltyCards_ = cardsToDraw;
        message_ = "Penalizare activa.";
    }

    void MacaoObserver::onPlayerCalledMacao(bool calledCorrectly) {
        message_ = calledCorrectly
            ? "Ai spus Macao!"
            : "Anunt Macao incorect.";
    }

    void MacaoObserver::onGameOver(bool humanWon) {
        message_ = humanWon
            ? "Ai castigat!"
            : "Botul a castigat.";
    }

    const std::string& MacaoObserver::message() const noexcept {
        return message_;
    }

    int MacaoObserver::penaltyCards() const noexcept {
        return penaltyCards_;
    }

} // namespace macao::ui