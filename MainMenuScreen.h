#ifndef MAIN_MENU_SCREEN_H
#define MAIN_MENU_SCREEN_H

#include "GameScreen.h"
#include "GameSettings.h"
#include "SoundManager.h"
#include <string>

// Pantalla inicial: permite elegir modo, nivel, alias, sonido y ver puntuaciones
class MainMenuScreen : public GameScreen {
private:
    const sf::Font& font_;
    GameSettings& settings_;
    SoundManager& sound_;
    bool editingAlias_;

    sf::FloatRect aliasBoxBounds_;
    sf::FloatRect levelBtnBounds_;
    sf::FloatRect manualBtnBounds_;
    sf::FloatRect intelligentBtnBounds_;
    sf::FloatRect scoresBtnBounds_;
    sf::FloatRect soundBtnBounds_;
    sf::FloatRect exitBtnBounds_;

    // Texto corto con las reglas del nivel activo
    std::string levelDescription() const;

    // Termina la edicion del alias; si quedo vacio vuelve al alias por defecto
    void finishAliasEditing();

public:
    // Construye el menu con referencias a la configuracion y al gestor de sonido
    MainMenuScreen(const sf::Font& font, GameSettings& settings, SoundManager& sound);

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window, ScreenId& nextScreen) override;
    void update(float dt, ScreenId& nextScreen) override;
    void render(sf::RenderWindow& window) override;
};

#endif
