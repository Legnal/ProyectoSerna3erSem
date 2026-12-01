#ifndef MANUAL_MODE_SCREEN_H
#define MANUAL_MODE_SCREEN_H

#include "GameScreen.h"
#include "Board.h"
#include "BoardRenderer.h"
#include "AStarSolver.h"
#include "DifficultyConfig.h"
#include "ScoreManager.h"
#include "SoundManager.h"
#include <string>

class ManualModeScreen : public GameScreen{
private:
    const sf::Font& font_;
    GameLevel level_;
    LevelRules rules_;
    Board board_;
    Board::Grid goal_;
    BoardRenderer renderer_;
    AStarSolver solver_;
    ScoreManager& scoreManager_;
    SoundManager& sound_;

    std::string alias_;
    int moves_;
    int score_;
    bool solved_;
    bool scoreSaved_;
    std::string statusMessage_;

    sf::FloatRect randomBtnBounds_;
    sf::FloatRect hintBtnBounds_;
    sf::FloatRect backBtnBounds_;

    //calcula los puntos ganados al resolver el tablero según nivel y movimientos
    int computeCompletionScore() const;

public:
    //construye la pantalla del modo manual para el nivel y alias indicados
    ManualModeScreen(const sf::Font& font,
                     GameLevel level,
                     ScoreManager& scoreManager,
                     const std::string& alias,
                     SoundManager& sound);

    //reinicia el tablero de forma aleatoria y resuelve la resolubilidad con la meta
    void startNewRandomGame();

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window, ScreenId& nextScreen) override;
    void update(float dt, ScreenId& nextScreen) override;
    void render(sf::RenderWindow& window) override;
};

#endif
