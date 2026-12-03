#pragma once

#include <SFML/Audio/Sound.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <string>

#include "imacao_observer.hpp"

namespace macao::ui {

    class MacaoObserver final : public macao::IMacaoObserver {
    public:
        MacaoObserver();

        void onCardPlayed(
            const macao::Card& card,
            bool playedByHuman
        ) override;

        void onCardDrawn(bool drawnByHuman) override;
        void onTurnChanged(macao::GamePhase phase) override;
        void onPenaltyAccumulated(int cardsToDraw) override;
        void onMacaoCalled(bool byHuman, bool calledCorrectly) override;
        void onGameOver(bool humanWon) override;

        const std::string& message() const noexcept;
        int penaltyCards() const noexcept;

    private:
        std::string message_;
        int penaltyCards_{ 0 };

        sf::SoundBuffer playBuffer_;
        sf::SoundBuffer drawBuffer_;
        sf::Sound playSound_;
        sf::Sound drawSound_;
        bool playSoundLoaded_{ false };
        bool drawSoundLoaded_{ false };
    };

} // namespace macao::ui