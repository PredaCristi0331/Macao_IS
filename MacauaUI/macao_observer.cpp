#include "macao_observer.hpp"

namespace macao::ui {

    MacaoObserver::MacaoObserver() {
        playSoundLoaded_ = playBuffer_.loadFromFile("Assets/sounds/card_play.wav");
        if (playSoundLoaded_) {
            playSound_.setBuffer(playBuffer_);
        }

        drawSoundLoaded_ = drawBuffer_.loadFromFile("Assets/sounds/card_draw.wav");
        if (drawSoundLoaded_) {
            drawSound_.setBuffer(drawBuffer_);
        }
    }

    void MacaoObserver::onCardPlayed(
        const macao::Card&,
        bool playedByHuman
    ) {
        if (playSoundLoaded_) {
            playSound_.play();
        }

        message_ = playedByHuman
            ? "Ai jucat o carte."
            : "Botul a jucat o carte.";
    }

    void MacaoObserver::onCardDrawn(bool drawnByHuman) {
        if (drawSoundLoaded_) {
           drawSound_.play();
        }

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

    void MacaoObserver::onMacaoCalled(
        bool byHuman,
        bool calledCorrectly
    ) {
        if (byHuman && calledCorrectly) {
            message_ = "Ai anuntat Macao!";
        }
        else if (byHuman) {
            message_ = "Ai uitat Macao: tragi 5 carti.";
        }
        else {
            message_ = "Botul a anuntat Macao.";
        }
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