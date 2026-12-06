#include "macao_observer.hpp"

namespace macao::ui {
    namespace {

        const char* suitName(macao::CardSuit suit) noexcept {
            switch (suit) {
            case macao::CardSuit::Hearts:   return "INIMA";
            case macao::CardSuit::Diamonds: return "ROMB";
            case macao::CardSuit::Clubs:    return "TREFLA";
            case macao::CardSuit::Spades:   return "PICA";
            default:                        return "";
            }
        }

        std::string formatSkipMessage(bool skippedHuman, int turns) {
            const int count = turns > 0 ? turns : 1;
            const std::string turnWord = count == 1 ? " tura." : " ture.";
            return skippedHuman
                ? ("Stai " + std::to_string(count) + turnWord)
                : ("Botul sta " + std::to_string(count) + turnWord);
        }

    } // namespace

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
        penaltyCards_ = cardsToDraw > 0 ? cardsToDraw : 0;
        if (penaltyCards_ > 0) {
            message_ = "Penalizare activa.";
        }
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
        requestedSuit_.reset();
        pendingSkips_ = 0;
        penaltyCards_ = 0;
        message_ = humanWon
            ? "Ai castigat!"
            : "Botul a castigat.";
    }

    void MacaoObserver::onSuitRequested(std::optional<macao::CardSuit> suit) {
        requestedSuit_ = suit;
    }

    void MacaoObserver::onTurnSkipped(bool skippedHuman, int skippedTurns) {
        message_ = formatSkipMessage(skippedHuman, skippedTurns);
    }

    void MacaoObserver::onSkipAccumulated(int pendingSkips) {
        pendingSkips_ = pendingSkips > 0 ? pendingSkips : 0;
    }

    std::string MacaoObserver::message() const {
        std::string combined = message_;

        if (pendingSkips_ > 0) {
            if (!combined.empty()) {
                combined += " | ";
            }
            combined += "Ture de stat: ";
            combined += std::to_string(pendingSkips_);
        }

        if (requestedSuit_.has_value()) {
            if (!combined.empty()) {
                combined += " | ";
            }
            combined += "Simbol cerut: ";
            combined += suitName(*requestedSuit_);
        }

        return combined;
    }

    int MacaoObserver::penaltyCards() const noexcept {
        return penaltyCards_;
    }

} // namespace macao::ui