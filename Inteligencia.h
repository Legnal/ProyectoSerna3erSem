
#ifndef INTELLIGENT_MODE_SCREEN_H
#define INTELLIGENT_MODE_SCREEN_H

#include "GameScreen.h"
#include "Board.h"
#include "BoardRenderer.h"
#include "AStarSolver.h"
#include "DifficultyConfig.h"
#include <vector>
#include <string>

class IntelligentModeScreen : public GameScreen {
private:
    const sf::Font& font_;
    GameLevel level_;
    LevelRules rules_;

    Board::Grid startGrid_;
    Board::Grid goalGrid_;
    Board currentBoard_;
    BoardRenderer renderer_;
    AStarSolver solver_;

    std::vector<Board::Grid> solutionPath_;
    std::size_t currentStep_;
    bool autoPlay_;
    float stepTimer_;
    float stepInterval_;
    std::string statusMessage_;

    sf::FloatRect solveBtnBounds_;
    sf::FloatRect nextStepBtnBounds_;
    sf::FloatRect toggleAutoBtnBounds_;
    sf::FloatRect sampleConfigBtnBounds_;
    sf::FloatRect backBtnBounds_;

    // Valida que la cuadrícula contenga exactamente los números del 0 al 8 sin repetir.
    static bool isValidPermutation(const Board::Grid& grid);

public:
    // Inicializa el modo inteligente con estados inicial y meta configurables.
    IntelligentModeScreen(const sf::Font& font,
                          GameLevel level,
                          const Board::Grid& startGrid,
                          const Board::Grid& goalGrid);

    // Actualiza el estado inicial y meta validando su formato y resolubilidad.
    bool setStartAndGoal(const Board::Grid& startGrid, const Board::Grid& goalGrid);

    // Ejecuta A* para calcular la traza completa de solución.
    void computeSolution();

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window, ScreenId& nextScreen) override;
    void update(float dt, ScreenId& nextScreen) override;
    void render(sf::RenderWindow& window) override;
};

#endif
