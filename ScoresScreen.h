#ifndef SCORES_SCREEN_H
#define SCORES_SCREEN_H

#include "GameScreen.h"
#include "ScoreManager.h"

// Pantalla con el reporte de jugadores ordenado de mayor a menor puntuacion
class ScoresScreen : public GameScreen {
private:
    static constexpr std::size_t kVisibleRows = 10;

    const sf::Font& font_;
    ScoreManager& scoreManager_;
    std::size_t scrollOffset_;
    sf::FloatRect backBtnBounds_;

    void scrollBy(int rowsDelta);

public:
    // Recarga las puntuaciones desde el archivo al abrir la pantalla.
    ScoresScreen(const sf::Font& font, ScoreManager& scoreManager);

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window, ScreenId& nextScreen) override;
    void update(float dt, ScreenId& nextScreen) override;
    void render(sf::RenderWindow& window) override;
};

#endif
