#ifndef GAME_SETTINGS_H
#define GAME_SETTINGS_H

#include "DifficultyConfig.h"
#include <string>

// Opciones elegidas por el jugador en el menu principal y compartidas entre pantallas
struct GameSettings {
    GameLevel level = GameLevel::Level1_Classic;
    std::string alias = "Jugador1";             
};

#endif
