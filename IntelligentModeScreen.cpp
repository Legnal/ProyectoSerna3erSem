#include "IntelligentModeScreen.h"
#include "UiHelpers.h"
#include <algorithm>
#include <array>

IntelligentModeScreen::IntelligentModeScreen(const sf::Font& font, GameLevel level, SoundManager& sound)
    : font_(font),
      level_(level),
      rules_(getLevelRules(level)),
      sound_(sound),
      startGrid_({{{{1, 2, 3}}, {{4, 5, 6}}, {{7, 8, 0}}}}),
      goalGrid_({{{{1, 2, 3}}, {{4, 5, 6}}, {{7, 8, 0}}}}),
      currentBoard_(),
      renderer_(kBoardX, kBoardY, kTileSize, kTileGap),
      currentStep_(0),
      autoPlay_(false),
      stepTimer_(0.0f),
      stepInterval_(0.65f),
      statusMessage_(""),
      editTarget_(EditTarget::None),
      selectedCell_({-1, -1}),
      randomStartBtnBounds_({470.0f, 120.0f}, {270.0f, 42.0f}),
      editStartBtnBounds_({470.0f, 170.0f}, {270.0f, 42.0f}),
      editGoalBtnBounds_({470.0f, 220.0f}, {270.0f, 42.0f}),
      solveBtnBounds_({470.0f, 270.0f}, {270.0f, 42.0f}),
      nextStepBtnBounds_({470.0f, 320.0f}, {270.0f, 42.0f}),
      toggleAutoBtnBounds_({470.0f, 370.0f}, {270.0f, 42.0f}),
      backBtnBounds_({470.0f, 420.0f}, {270.0f, 42.0f}) {
    generateRandomStart();
}

bool IntelligentModeScreen::isValidPermutation(const Board::Grid& grid) {
    std::array<bool, 9> seen{};
    seen.fill(false);
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            const int v = grid[r][c];
            if (v < 0 || v > 8 || seen[v]) {
                return false;
            }
            seen[v] = true;
        }
    }
    return true;
}

void IntelligentModeScreen::resetPlayback() {
    solutionPath_.clear();
    currentStep_ = 0;
    autoPlay_ = false;
    stepTimer_ = 0.0f;
    currentBoard_ = Board(startGrid_);
}

void IntelligentModeScreen::refreshStatusForGrids() {
    if (!isValidPermutation(startGrid_) || !isValidPermutation(goalGrid_)) {
        statusMessage_ = "Error: estado invalido (debe usar 0..8 sin repetir).";
    } else if (!Board::isSolvable(startGrid_, goalGrid_)) {
        statusMessage_ = "Sin solucion: la meta no es alcanzable desde el inicio.";
    } else if (startGrid_ == goalGrid_) {
        statusMessage_ = "El inicio ya es igual a la meta.";
    } else {
        statusMessage_ = "Estados validos. Pulsa 'Resolver con A*'.";
    }
}

void IntelligentModeScreen::generateRandomStart() {
    Board shuffled(goalGrid_);
    do {
        shuffled = Board(goalGrid_);
        shuffled.randomize(std::max(rules_.shuffleMoves, 30));
    } while (shuffled.isGoal(goalGrid_));

    startGrid_ = shuffled.getGrid();
    editTarget_ = EditTarget::None;
    selectedCell_ = {-1, -1};
    resetPlayback();
    statusMessage_ = "Inicio aleatorio generado. Pulsa 'Resolver con A*'.";
}

void IntelligentModeScreen::toggleEditing(EditTarget target) {
    selectedCell_ = {-1, -1};
    resetPlayback();
    if (editTarget_ == target) {
        editTarget_ = EditTarget::None;
        refreshStatusForGrids();
        return;
    }
    editTarget_ = target;
    statusMessage_ = (target == EditTarget::Start)
        ? "Editando inicio: clic en dos casillas para intercambiarlas."
        : "Editando meta: clic en dos casillas para intercambiarlas.";
}

void IntelligentModeScreen::handleEditClick(int row, int col) {
    if (selectedCell_.first == -1) {
        selectedCell_ = {row, col};
        return;
    }
    if (selectedCell_ == std::make_pair(row, col)) {
        selectedCell_ = {-1, -1}; // Segundo clic en la misma casilla: se deselecciona
        return;
    }

    Board::Grid& target = (editTarget_ == EditTarget::Start) ? startGrid_ : goalGrid_;
    std::swap(target[selectedCell_.first][selectedCell_.second], target[row][col]);
    selectedCell_ = {-1, -1};
    resetPlayback();
    refreshStatusForGrids();
}

void IntelligentModeScreen::computeSolution() {
    editTarget_ = EditTarget::None;
    selectedCell_ = {-1, -1};
    resetPlayback();

    if (!Board::isSolvable(startGrid_, goalGrid_)) {
        statusMessage_ = "No existe traza de solucion entre inicio y meta.";
        return;
    }

    const SolveResult res = solver_.solve(startGrid_, goalGrid_, rules_.maxSolveNodes);
    if (res.found && !res.path.empty()) {
        solutionPath_ = res.path;
        currentBoard_ = Board(solutionPath_[0]);
        statusMessage_ = "Solucion encontrada en " + std::to_string(solutionPath_.size() - 1) +
                         " pasos (" + std::to_string(res.nodesExpanded) + " nodos).";
    } else {
        statusMessage_ = "No se encontro ruta dentro del limite de nodos.";
    }
}

bool IntelligentModeScreen::advanceStep() {
    if (solutionPath_.empty() || currentStep_ + 1 >= solutionPath_.size()) {
        return false;
    }
    ++currentStep_;
    currentBoard_ = Board(solutionPath_[currentStep_]);
    sound_.playMove();
    if (currentStep_ + 1 == solutionPath_.size()) {
        statusMessage_ = "Recorrido completado.";
        sound_.playWin();
    }
    return true;
}

void IntelligentModeScreen::handleEvent(const sf::Event& event, const sf::RenderWindow& window, ScreenId& nextScreen) {
    const auto* mousePress = event.getIf<sf::Event::MouseButtonPressed>();
    if (!mousePress || mousePress->button != sf::Mouse::Button::Left) {
        return;
    }

    const sf::Vector2f mousePos = window.mapPixelToCoords(mousePress->position);

    if (backBtnBounds_.contains(mousePos)) {
        nextScreen = ScreenId::MainMenu;
    } else if (randomStartBtnBounds_.contains(mousePos)) {
        generateRandomStart();
    } else if (editStartBtnBounds_.contains(mousePos)) {
        toggleEditing(EditTarget::Start);
    } else if (editGoalBtnBounds_.contains(mousePos)) {
        toggleEditing(EditTarget::Goal);
    } else if (solveBtnBounds_.contains(mousePos)) {
        computeSolution();
    } else if (nextStepBtnBounds_.contains(mousePos)) {
        if (solutionPath_.empty()) {
            statusMessage_ = "Primero pulsa 'Resolver con A*'.";
        } else {
            advanceStep();
        }
    } else if (toggleAutoBtnBounds_.contains(mousePos)) {
        if (!solutionPath_.empty()) {
            autoPlay_ = !autoPlay_;
            statusMessage_ = autoPlay_ ? "Reproduccion automatica activada." : "Reproduccion en pausa.";
        } else {
            statusMessage_ = "Primero pulsa 'Resolver con A*'.";
        }
    } else if (editTarget_ != EditTarget::None) {
        const auto cell = renderer_.pixelToCell(mousePos.x, mousePos.y);
        if (cell.first != -1 && cell.second != -1) {
            handleEditClick(cell.first, cell.second);
        }
    }
}

void IntelligentModeScreen::update(float dt, ScreenId&) {
    if (!autoPlay_ || solutionPath_.empty()) {
        return;
    }

    stepTimer_ += dt;
    if (stepTimer_ >= stepInterval_) {
        stepTimer_ = 0.0f;
        if (!advanceStep()) {
            autoPlay_ = false;
        } else if (currentStep_ + 1 >= solutionPath_.size()) {
            autoPlay_ = false; // Llego a la meta.
        }
    }
}

void IntelligentModeScreen::render(sf::RenderWindow& window) {
    // Elige que tablero mostrar
    Board shown = currentBoard_;
    std::string boardLabel = solutionPath_.empty() ? "Inicio" : "Traza de la solucion";
    if (editTarget_ == EditTarget::Start) {
        shown = Board(startGrid_);
        boardLabel = "Inicio (editable)";
    } else if (editTarget_ == EditTarget::Goal) {
        shown = Board(goalGrid_);
        boardLabel = "Meta (editable)";
    }

    sf::Text label(font_, boardLabel, 22);
    label.setFillColor(sf::Color(140, 210, 255));
    label.setPosition({kBoardX, 75.0f});
    window.draw(label);

    renderer_.draw(window, shown, font_, false);

    // Resalta la casilla seleccionada durante la edicion
    if (editTarget_ != EditTarget::None && selectedCell_.first != -1) {
        sf::RectangleShape mark({kTileSize, kTileSize});
        mark.setPosition({kBoardX + selectedCell_.second * (kTileSize + kTileGap),
                          kBoardY + selectedCell_.first * (kTileSize + kTileGap)});
        mark.setFillColor(sf::Color::Transparent);
        mark.setOutlineThickness(4.0f);
        mark.setOutlineColor(sf::Color(255, 210, 80));
        window.draw(mark);
    }

    const sf::Color activeEdit(200, 150, 40);
    drawButton(window, font_, randomStartBtnBounds_, "Inicio aleatorio", sf::Color(95, 80, 155));
    drawButton(window, font_, editStartBtnBounds_, "Editar inicio",
               editTarget_ == EditTarget::Start ? activeEdit : sf::Color(70, 80, 105));
    drawButton(window, font_, editGoalBtnBounds_, "Editar meta",
               editTarget_ == EditTarget::Goal ? activeEdit : sf::Color(70, 80, 105));
    drawButton(window, font_, solveBtnBounds_, "Resolver con A*", sf::Color(50, 125, 200));
    drawButton(window, font_, nextStepBtnBounds_, "Siguiente paso", sf::Color(65, 145, 110));
    drawButton(window, font_, toggleAutoBtnBounds_,
               autoPlay_ ? "Pausar traza" : "Auto-reproducir traza", sf::Color(150, 105, 45));
    drawButton(window, font_, backBtnBounds_, "Volver al menu", sf::Color(120, 55, 65));

    const std::string stepText = solutionPath_.empty()
        ? "0 / 0"
        : (std::to_string(currentStep_) + " / " + std::to_string(solutionPath_.size() - 1));

    sf::Text info(
        font_,
        "Paso actual: " + stepText +
        "\nEstado: " + statusMessage_,
        18);
    info.setFillColor(sf::Color(225, 232, 245));
    info.setPosition({80.0f, 485.0f});
    window.draw(info);
}
