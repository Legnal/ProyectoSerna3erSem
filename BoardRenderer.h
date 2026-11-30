
#ifndef BOARD_RENDERER_H
#define BOARD_RENDERER_H

#include "board.h"
#include <SFML/Graphics.hpp>
#include <utility>

class BoardRenderer{
private:
    float originX_;
    float originY_;
    float tileSize_;
    float gap_;

public:
    // Configura posición inicial y tamaño de las piezas en píxeles.
    BoardRenderer(float originX, float originY, float tileSize, float gap);

    //Convierte coordenadas de píxel (x, y) a fila, columna del tablero.
    //devuelve {-1, -1} si el clic está fuera de la cuadrícula.
    std::pair<int, int> pixelToCell(float x, float y) const;

    //Dibuja el tablero, resaltando opcionalmente las piezas que pueden moverse.
    void draw(sf::RenderWindow& window,
              const Board& board,
              const sf::Font& font,
              bool highlightMovable = false) const;
};

#endif