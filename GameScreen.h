

#ifndef GAME_SCREEN_H
#define GAME_SCREEN_H

#include <SFML/Graphics.hpp>

enum class ScreenId{
    MainMenu,
    ManualMode,
    IntelligentMode,
    Scores,
    Exit
};

class GameScreen {
public:
    virtual ~GameScreen() = default;

    // Procesa eventos de ventana, ratón o teclado
    virtual void handleEvent(const sf::Event& event, const sf::RenderWindow& window, ScreenId& nextScreen) = 0;

    // Actualiza el estado interno de la pantalla según el tiempo transcurrido
    virtual void update(float dt, ScreenId& nextScreen) = 0;

    // Dibuja los elementos visuales en la ventana SFML
    virtual void render(sf::RenderWindow& window) = 0;
};

#endif