#pragma once

#include <string>
#include "imacao_observer.hpp"

namespace macao::ui {

    class MacaoUiObserver : public IMacaoObserver {
    private:
        std::string lastMessage_ = "Incepe jocul!";

    public:
        MacaoUiObserver() = default;
        ~MacaoUiObserver() override = default;

        void onCardPlayed(const Card& /*card*/, bool playedByHuman) override {
            lastMessage_ = playedByHuman ? "Ai jucat o carte." : "Botul a jucat o carte.";
        }

        void onCardDrawn(bool drawnByHuman) override {
            lastMessage_ = drawnByHuman ? "Ai tras o carte." : "Botul a tras o carte.";
        }

        void onTurnChanged(GamePhase phase) override {
            if (phase == GamePhase::PlayerTurn) {
                lastMessage_ = "Randul tau!";
            }
            else if (phase == GamePhase::BotTurn) {
                lastMessage_ = "Randul botului...";
            }
        }

        void onPenaltyAccumulated(int cardsToDraw) override {
            lastMessage_ = "Penalizare activa: " + std::to_string(cardsToDraw) + " carti!";
        }

        void onPlayerCalledMacao(bool calledCorrectly) override {
            lastMessage_ = calledCorrectly ? "Macao valid!" : "Ai strigat Macao gresit!";
        }

        void onGameOver(bool humanWon) override {
            lastMessage_ = humanWon ? "Ai castigat!" : "Botul a castigat!";
        }

        const std::string& lastMessage() const {
            return lastMessage_;
        }
    };

} // namespace macao::ui