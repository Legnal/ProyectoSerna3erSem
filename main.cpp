
#include "GameScreen.h"
#include "ManualModeScreen.h"
#include "IntelligentModeScreen.h"
#include "ScoreManager.h"
#include "DifficultyConfig.h"
#include <SFML/Graphics.hpp>
#include <memory>
#include <iostream>
#include <vector>
#include <string>

int main() {
    sf::RenderWindow window(sf::VideoMode({800u, 600u}), "8-Puzzle - Estructuras de Datos II");
    window.setFramerateLimit(60);

    sf::Font font;
    // Rutas candidatas: primero la del proyecto, luego la fuente del sistema Windows
    const std::vector<std::string> fontPaths = {
        "assets/arial.ttf",
        "C:/Windows/Fonts/arial.ttf"
    };

    bool fontLoaded = false;
    for (const std::string& path : fontPaths) {
        if (font.openFromFile(path)) {
            fontLoaded = true;
            break;
        }
    }

    if (!fontLoaded) {
        std::cerr << "Error: no se pudo cargar ninguna fuente. Coloca arial.ttf en assets/.\n";
        return 1; // Evita ejecutar el juego con una fuente inválida
    }

    ScoreManager scoreManager("scores.txt");
    GameLevel activeLevel = GameLevel::Level1_Classic;
    ScreenId currentScreen = ScreenId::ManualMode;

    Board::Grid defaultStart = {{{{1, 2, 3}}, {{0, 4, 6}}, {{7, 5, 8}}}};
    Board::Grid defaultGoal  = {{{{1, 2, 3}}, {{4, 5, 6}}, {{7, 8, 0}}}};

    std::unique_ptr<GameScreen> screen =
        std::make_unique<ManualModeScreen>(font, activeLevel, scoreManager, "Seren");

    sf::Clock clock;

    while (window.isOpen()) {
        const float dt = clock.restart().asSeconds();
        ScreenId nextScreen = currentScreen;

        while (const std::optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (screen) {
                screen->handleEvent(*event, window, nextScreen);
            }
        }

        if (screen) {
            screen->update(dt, nextScreen);
        }

        if (nextScreen != currentScreen) {
            currentScreen = nextScreen;
            if (currentScreen == ScreenId::ManualMode) {
                screen = std::make_unique<ManualModeScreen>(font, activeLevel, scoreManager, "Seren");
            } else if (currentScreen == ScreenId::IntelligentMode) {
                screen = std::make_unique<IntelligentModeScreen>(font, activeLevel, defaultStart, defaultGoal);
            } else if (currentScreen == ScreenId::Exit) {
                window.close();
            }
        }

        window.clear(sf::Color(18, 22, 32));
        if (screen) {
            screen->render(window);
        }
        window.display();
    }

    return 0;
}