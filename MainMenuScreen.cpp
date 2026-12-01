#include "MainMenuScreen.h"
#include "UiHelpers.h"

MainMenuScreen::MainMenuScreen(const sf::Font& font, GameSettings& settings, SoundManager& sound)
    : font_(font),
      settings_(settings),
      sound_(sound),
      editingAlias_(false),
      aliasBoxBounds_({250.0f, 112.0f}, {300.0f, 40.0f}),
      levelBtnBounds_({250.0f, 166.0f}, {300.0f, 48.0f}),
      manualBtnBounds_({250.0f, 226.0f}, {300.0f, 48.0f}),
      intelligentBtnBounds_({250.0f, 286.0f}, {300.0f, 48.0f}),
      scoresBtnBounds_({250.0f, 346.0f}, {300.0f, 48.0f}),
      soundBtnBounds_({250.0f, 406.0f}, {300.0f, 48.0f}),
      exitBtnBounds_({250.0f, 466.0f}, {300.0f, 48.0f}) {}

std::string MainMenuScreen::levelDescription() const {
    const LevelRules rules = getLevelRules(settings_.level);
    return "Mezcla: " + std::to_string(rules.shuffleMoves) +
           " mov | Profundidad de pista: " + std::to_string(rules.maxSuggestionDepth) +
           " | Puntos base: " + std::to_string(rules.basePointsPerMove);
}

void MainMenuScreen::finishAliasEditing() {
    editingAlias_ = false;
    if (settings_.alias.empty()) {
        settings_.alias = "Jugador1";
    }
}

void MainMenuScreen::handleEvent(const sf::Event& event, const sf::RenderWindow& window, ScreenId& nextScreen) {
    // Captura de texto para el alias (sin espacios ni '|', maximo 20 caracteres).
    if (const auto* text = event.getIf<sf::Event::TextEntered>()) {
        if (!editingAlias_) {
            return;
        }
        const char32_t ch = text->unicode;
        if (ch == 8) {                                   // Retroceso
            if (!settings_.alias.empty()) {
                settings_.alias.pop_back();
            }
        } else if (ch == 13 || ch == 10) {               // Enter
            finishAliasEditing();
        } else if (ch > 32 && ch < 127 && ch != '|' && settings_.alias.size() < 20) {
            settings_.alias.push_back(static_cast<char>(ch));
        }
        return;
    }

    const auto* mousePress = event.getIf<sf::Event::MouseButtonPressed>();
    if (!mousePress || mousePress->button != sf::Mouse::Button::Left) {
        return;
    }

    const sf::Vector2f mousePos = window.mapPixelToCoords(mousePress->position);

    if (aliasBoxBounds_.contains(mousePos)) {
        if (!editingAlias_) {
            editingAlias_ = true;
            settings_.alias.clear(); // Empieza a escribir un alias nuevo.
        }
        return;
    }
    if (editingAlias_) {
        finishAliasEditing();
    }

    if (levelBtnBounds_.contains(mousePos)) {
        settings_.level = (settings_.level == GameLevel::Level1_Classic)
                              ? GameLevel::Level2_Challenge
                              : GameLevel::Level1_Classic;
    } else if (manualBtnBounds_.contains(mousePos)) {
        nextScreen = ScreenId::ManualMode;
    } else if (intelligentBtnBounds_.contains(mousePos)) {
        nextScreen = ScreenId::IntelligentMode;
    } else if (scoresBtnBounds_.contains(mousePos)) {
        nextScreen = ScreenId::Scores;
    } else if (soundBtnBounds_.contains(mousePos)) {
        sound_.setEnabled(!sound_.isEnabled());
    } else if (exitBtnBounds_.contains(mousePos)) {
        nextScreen = ScreenId::Exit;
    }
}

void MainMenuScreen::update(float, ScreenId&) {}

void MainMenuScreen::render(sf::RenderWindow& window) {
    drawCenteredText(window, font_, "8-Puzzle", 44, sf::Color(225, 232, 245), {400.0f, 50.0f});

    // Cuadro de texto del alias.
    sf::Text aliasLabel(font_, "Alias del jugador (clic para editar, Enter para aceptar):", 14);
    aliasLabel.setFillColor(sf::Color(170, 180, 200));
    aliasLabel.setPosition({150.0f, 90.0f});
    window.draw(aliasLabel);

    sf::RectangleShape aliasBox(aliasBoxBounds_.size);
    aliasBox.setPosition(aliasBoxBounds_.position);
    aliasBox.setFillColor(sf::Color(30, 35, 48));
    aliasBox.setOutlineThickness(2.0f);
    aliasBox.setOutlineColor(editingAlias_ ? sf::Color(140, 210, 255) : sf::Color(70, 82, 110));
    window.draw(aliasBox);

    const std::string aliasText = settings_.alias + (editingAlias_ ? "_" : "");
    sf::Text aliasValue(font_, aliasText, 20);
    aliasValue.setFillColor(sf::Color::White);
    aliasValue.setPosition({aliasBoxBounds_.position.x + 10.0f, aliasBoxBounds_.position.y + 6.0f});
    window.draw(aliasValue);

    const std::string levelName = (settings_.level == GameLevel::Level1_Classic)
                                      ? "Nivel: 1 - Clasico"
                                      : "Nivel: 2 - Reto";
    drawButton(window, font_, levelBtnBounds_, levelName, sf::Color(95, 80, 155));
    drawButton(window, font_, manualBtnBounds_, "Modo manual", sf::Color(45, 110, 180));
    drawButton(window, font_, intelligentBtnBounds_, "Modo inteligente (A*)", sf::Color(40, 145, 105));
    drawButton(window, font_, scoresBtnBounds_, "Puntuaciones", sf::Color(150, 105, 45));
    drawButton(window, font_, soundBtnBounds_,
               sound_.isEnabled() ? "Sonido: activado" : "Sonido: desactivado",
               sf::Color(70, 80, 105));
    drawButton(window, font_, exitBtnBounds_, "Salir", sf::Color(120, 55, 65));

    drawCenteredText(window, font_, levelDescription(), 15, sf::Color(170, 180, 200), {400.0f, 550.0f});
}
