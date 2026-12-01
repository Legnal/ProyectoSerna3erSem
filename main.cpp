#include "GameScreen.h"
#include "GameSettings.h"
#include "MainMenuScreen.h"
#include "ManualModeScreen.h"
#include "IntelligentModeScreen.h"
#include "ScoresScreen.h"
#include "ScoreManager.h"
#include "SoundManager.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace {
bool loadFirstAvailableFont(sf::Font& font) {
    const std::vector<std::string> candidatePaths = {
        "assets/arial.ttf",
        "assets/DejaVuSans.ttf",
        "../assets/arial.ttf",
        "../assets/DejaVuSans.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf"
    };
    for (const std::string& path : candidatePaths) {
        if (font.openFromFile(path)) {
            return true;
        }
    }
    return false;
}

// Crea la pantalla correspondiente al identificador (polimorfismo sobre GameScreen)
// Devuelve nullptr para ScreenId::Exit
std::unique_ptr<GameScreen> createScreen(ScreenId id,
                                         const sf::Font& font,
                                         GameSettings& settings,
                                         ScoreManager& scoreManager,
                                         SoundManager& soundManager) {
    switch (id) {
        case ScreenId::MainMenu:
            return std::make_unique<MainMenuScreen>(font, settings, soundManager);
        case ScreenId::ManualMode:
            return std::make_unique<ManualModeScreen>(font, settings.level, scoreManager,
                                                      settings.alias, soundManager);
        case ScreenId::IntelligentMode:
            return std::make_unique<IntelligentModeScreen>(font, settings.level, soundManager);
        case ScreenId::Scores:
            return std::make_unique<ScoresScreen>(font, scoreManager);
        case ScreenId::Exit:
            break;
    }
    return nullptr;
}

}

int main() {
    sf::RenderWindow window(sf::VideoMode({800u, 600u}), "8-Puzzle - Estructuras de Datos II");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!loadFirstAvailableFont(font)) {
        std::cerr << "Error: no se pudo cargar ninguna fuente. Coloca arial.ttf o DejaVuSans.ttf en la carpeta assets/.\n";
        return 1;
    }

    ScoreManager scoreManager("scores.txt");

    SoundManager soundManager;
    soundManager.loadEffects("assets/move.wav", "assets/win.wav"); // Si faltan, el juego sigue sin sonido

    GameSettings settings;
    ScreenId currentScreen = ScreenId::MainMenu;
    std::unique_ptr<GameScreen> screen =
        createScreen(currentScreen, font, settings, scoreManager, soundManager);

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
            if (currentScreen == ScreenId::Exit) {
                window.close();
            } else {
                screen = createScreen(currentScreen, font, settings, scoreManager, soundManager);
            }
        }

        window.clear(sf::Color(18, 22, 32));
        if (screen && window.isOpen()) {
            screen->render(window);
        }
        window.display();
    }

    return 0;
}
