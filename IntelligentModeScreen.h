#ifndef INTELLIGENT_MODE_SCREEN_H
#define INTELLIGENT_MODE_SCREEN_H

#include "GameScreen.h"
#include "Board.h"
#include "BoardRenderer.h"
#include "AStarSolver.h"
#include "DifficultyConfig.h"
#include "SoundManager.h"
#include <string>
#include <utility>
#include <vector>

class IntelligentModeScreen : public GameScreen {
private:
    // Que tablero esta editando el usuario en este moment
    enum class EditTarget { None, Start, Goal };

    const sf::Font& font_;
    GameLevel level_;
    LevelRules rules_;
    SoundManager& sound_;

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

    EditTarget editTarget_;
    std::pair<int, int> selectedCell_; // {-1, -1} si no hay casilla seleccionada

    sf::FloatRect randomStartBtnBounds_;
    sf::FloatRect editStartBtnBounds_;
    sf::FloatRect editGoalBtnBounds_;
    sf::FloatRect solveBtnBounds_;
    sf::FloatRect nextStepBtnBounds_;
    sf::FloatRect toggleAutoBtnBounds_;
    sf::FloatRect backBtnBounds_;

    static constexpr float kBoardX = 80.0f;
    static constexpr float kBoardY = 120.0f;
    static constexpr float kTileSize = 110.0f;
    static constexpr float kTileGap = 10.0f;

    static bool isValidPermutation(const Board::Grid& grid);

    void resetPlayback();

    void refreshStatusForGrids();

    void generateRandomStart();

    // Cambia el tablero en edición (o sale de edición si ya era el activo)
    void toggleEditing(EditTarget target);

    // Maneja un clic sobre la casilla (row, col) mientras se edita un tablero
    void handleEditClick(int row, int col);

    // Avanza un paso de la traza; devuelve false si ya estaba en el final
    bool advanceStep();

public:
    // Crea el modo inteligente: inicio aleatorio y meta clásica por defecto
    IntelligentModeScreen(const sf::Font& font, GameLevel level, SoundManager& sound);

    // Ejecuta A* para calcular la traza completa de solución
    void computeSolution();

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window, ScreenId& nextScreen) override;
    void update(float dt, ScreenId& nextScreen) override;
    void render(sf::RenderWindow& window) override;
};

#endif
