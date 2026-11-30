
#include "IntelligentModeScreen.h"
#include <array>

IntelligentModeScreen::IntelligentModeScreen(const sf::Font& font,
                                         GameLevel level,
                                         const Board::Grid& startGrid,
                                         const Board::Grid& goalGrid)
    : font_(font),
      level_(level),
      rules_(getLevelRules(level)),
      startGrid_(startGrid),
      goalGrid_(goalGrid),
      currentBoard_(startGrid),
      renderer_(80.0f, 120.0f, 110.0f, 10.0f),
      currentStep_(0),
      autoPlay_(false),
      stepTimer_(0.0f),
      stepInterval_(0.65f),
      statusMessage_("Listo para calcular ruta con A*."),
      solveBtnBounds_({470.0f, 120.0f}, {270.0f, 45.0f}),
      nextStepBtnBounds_({470.0f, 175.0f}, {270.0f, 45.0f}),
      toggleAutoBtnBounds_({470.0f, 230.0f}, {270.0f, 45.0f}),
      sampleConfigBtnBounds_({470.0f, 285.0f}, {270.0f, 45.0f}),
      backBtnBounds_({470.0f, 340.0f}, {270.0f, 45.0f}) {
    setStartAndGoal(startGrid, goalGrid);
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

bool IntelligentModeScreen::setStartAndGoal(const Board::Grid& startGrid, const Board::Grid& goalGrid) {
    if (!isValidPermutation(startGrid) || !isValidPermutation(goalGrid)) {
        statusMessage_ = "Error: estado inicial o meta invalido (debe usar 0..8 sin repetir).";
        return false;
    }

    startGrid_ = startGrid;
    goalGrid_ = goalGrid;
    currentBoard_ = Board(startGrid_);
    solutionPath_.clear();
    currentStep_ = 0;
    autoPlay_ = false;
    stepTimer_ = 0.0f;

    if (!Board::isSolvable(startGrid_, goalGrid_)) {
        statusMessage_ = "Sin solucion: la meta no es alcanzable desde el inicio.";
        return false;
    }

    statusMessage_ = "Estados validos y resolubles. Pulsa 'Resolver con A*'.";
    return true;
}

void IntelligentModeScreen::computeSolution() {
    solutionPath_.clear();
    currentStep_ = 0;
    autoPlay_ = false;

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

void IntelligentModeScreen::handleEvent(const sf::Event& event, const sf::RenderWindow& window, ScreenId& nextScreen) {
    const auto* mousePress = event.getIf<sf::Event::MouseButtonPressed>();
    if (!mousePress || mousePress->button != sf::Mouse::Button::Left) {
        return;
    }

    const sf::Vector2f mousePos = window.mapPixelToCoords(mousePress->position);

    if (backBtnBounds_.contains(mousePos)) {
        nextScreen = ScreenId::MainMenu;
    } else if (solveBtnBounds_.contains(mousePos)) {
        computeSolution();
    } else if (nextStepBtnBounds_.contains(mousePos)) {
        if (!solutionPath_.empty() && currentStep_ + 1 < solutionPath_.size()) {
            ++currentStep_;
            currentBoard_ = Board(solutionPath_[currentStep_]);
        }
    } else if (toggleAutoBtnBounds_.contains(mousePos)) {
        if (!solutionPath_.empty()) {
            autoPlay_ = !autoPlay_;
            statusMessage_ = autoPlay_ ? "Reproduccion automatica activada." : "Reproduccion en pausa.";
        }
    } else if (sampleConfigBtnBounds_.contains(mousePos)) {
        Board::Grid altStart = {{{{1, 2, 3}}, {{4, 0, 6}}, {{7, 5, 8}}}};
        Board::Grid altGoal  = {{{{1, 2, 3}}, {{4, 5, 6}}, {{7, 8, 0}}}};
        setStartAndGoal(altStart, altGoal);
    }
}

void IntelligentModeScreen::update(float dt, ScreenId&) {
    if (!autoPlay_ || solutionPath_.empty()) {
        return;
    }

    stepTimer_ += dt;
    if (stepTimer_ >= stepInterval_) {
        stepTimer_ = 0.0f;
        if (currentStep_ + 1 < solutionPath_.size()) {
            ++currentStep_;
            currentBoard_ = Board(solutionPath_[currentStep_]);
        } else {
            autoPlay_ = false;
            statusMessage_ = "Recorrido completado.";
        }
    }
}

void IntelligentModeScreen::render(sf::RenderWindow& window) {
    renderer_.draw(window, currentBoard_, font_, false);

    auto drawBtn = [&](const sf::FloatRect& b, const std::string& label, sf::Color col) {
        sf::RectangleShape rect(b.size);
        rect.setPosition(b.position);
        rect.setFillColor(col);
        window.draw(rect);

        sf::Text txt(font_, label, 17);
        txt.setFillColor(sf::Color::White);
        txt.setPosition({b.position.x + 12.0f, b.position.y + 11.0f});
        window.draw(txt);
    };

    drawBtn(solveBtnBounds_, "Resolver con A*", sf::Color(50, 125, 200));
    drawBtn(nextStepBtnBounds_, "Siguiente paso", sf::Color(65, 145, 110));
    drawBtn(toggleAutoBtnBounds_, autoPlay_ ? "Pausar traza" : "Auto-reproducir traza", sf::Color(150, 105, 45));
    drawBtn(sampleConfigBtnBounds_, "Cargar inicio/meta de prueba", sf::Color(95, 80, 155));
    drawBtn(backBtnBounds_, "Volver al menu", sf::Color(120, 55, 65));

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