
#include "ManualModeScreen.h"
#include <algorithm>

ManualModeScreen::ManualModeScreen(const sf::Font& font,
                                 GameLevel level,
                                 ScoreManager& scoreManager,
                                 const std::string& alias)
    : font_(font),
      level_(level),
      rules_(getLevelRules(level)),
      board_(),
      goal_({{{{1, 2, 3}}, {{4, 5, 6}}, {{7, 8, 0}}}}),
      renderer_(80.0f, 120.0f, 110.0f, 10.0f),
      scoreManager_(scoreManager),
      alias_(alias.empty() ? "Jugador1" : alias),
      moves_(0),
      score_(0),
      solved_(false),
      scoreSaved_(false),
      statusMessage_("Haz clic en una pieza adyacente al espacio vacio."),
      randomBtnBounds_({470.0f, 130.0f}, {260.0f, 48.0f}),
      hintBtnBounds_({470.0f, 195.0f}, {260.0f, 48.0f}),
      backBtnBounds_({470.0f, 260.0f}, {260.0f, 48.0f}) {
    startNewRandomGame();
}

int ManualModeScreen::computeCompletionScore() const {
    const int bonus = std::max(100, 1500 - moves_ * 20);
    return rules_.basePointsPerMove * 5 + bonus;
}

void ManualModeScreen::startNewRandomGame() {
    board_ = Board(goal_);
    board_.randomize(rules_.shuffleMoves);
    while (board_.isGoal(goal_) || !Board::isSolvable(board_.getGrid(), goal_)) {
        board_ = Board(goal_);
        board_.randomize(rules_.shuffleMoves);
    }
    moves_ = 0;
    score_ = 0;
    solved_ = false;
    scoreSaved_ = false;
    statusMessage_ = "Nuevo juego aleatorio generado.";
}

void ManualModeScreen::handleEvent(const sf::Event& event, const sf::RenderWindow& window, ScreenId& nextScreen) {
    const auto* mousePress = event.getIf<sf::Event::MouseButtonPressed>();
    if (!mousePress || mousePress->button != sf::Mouse::Button::Left) {
        return;
    }

    const sf::Vector2f mousePos = window.mapPixelToCoords(mousePress->position);

    if (backBtnBounds_.contains(mousePos)) {
        nextScreen = ScreenId::MainMenu;
        return;
    }

    if (randomBtnBounds_.contains(mousePos)) {
        startNewRandomGame();
        return;
    }

    if (hintBtnBounds_.contains(mousePos) && !solved_) {
        const auto suggestion = solver_.suggestNextMove(
            board_.getGrid(), goal_, rules_.maxSuggestionDepth, 20000);
        if (suggestion.first) {
            board_ = Board(suggestion.second);
            ++moves_;
            statusMessage_ = "Movimiento sugerido por A* aplicado.";
        } else {
            statusMessage_ = "No se pudo generar sugerencia desde este estado.";
        }
    } else if (!solved_) {
        const auto cell = renderer_.pixelToCell(mousePos.x, mousePos.y);
        if (cell.first != -1 && cell.second != -1) {
            if (board_.moveTile(cell.first, cell.second)) {
                ++moves_;
                statusMessage_ = "Pieza desplazada.";
            } else {
                statusMessage_ = "Movimiento invalido: la pieza no esta junto al espacio.";
            }
        }
    }

    if (!solved_ && board_.isGoal(goal_)) {
        solved_ = true;
        score_ = computeCompletionScore();
        scoreSaved_ = scoreManager_.addOrAccumulateScore(alias_, score_);
        statusMessage_ = scoreSaved_
            ? "Resuelto! Puntos guardados para " + alias_ + "."
            : "Resuelto! No se pudo guardar puntuacion.";
    }
}

void ManualModeScreen::update(float, ScreenId&) {}

void ManualModeScreen::render(sf::RenderWindow& window) {
    renderer_.draw(window, board_, font_, true);

    auto drawButton = [&](const sf::FloatRect& bounds, const std::string& label, sf::Color fill) {
        sf::RectangleShape btn(bounds.size);
        btn.setPosition(bounds.position);
        btn.setFillColor(fill);
        window.draw(btn);

        sf::Text txt(font_, label, 18);
        txt.setFillColor(sf::Color::White);
        txt.setPosition({bounds.position.x + 14.0f, bounds.position.y + 12.0f});
        window.draw(txt);
    };

    drawButton(randomBtnBounds_, "Nuevo juego aleatorio", sf::Color(45, 110, 180));
    drawButton(hintBtnBounds_, "Sugerir movimiento (A*)", sf::Color(40, 145, 105));
    drawButton(backBtnBounds_, "Volver al menu", sf::Color(120, 55, 65));

    sf::Text info(
        font_,
        "Jugador: " + alias_ +
        "\nMovimientos: " + std::to_string(moves_) +
        "\nPuntaje obtenido: " + std::to_string(score_) +
        "\nEstado: " + statusMessage_,
        18);
    info.setFillColor(sf::Color(225, 232, 245));
    info.setPosition({80.0f, 485.0f});
    window.draw(info);
}