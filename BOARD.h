
#ifndef BOARD_H
#define BOARD_H

#include <array>
#include <vector>
#include <utility>
#include <string>

class Board {
public:
    using Grid = std::array<std::array<int, 3>, 3>;

private:
    Grid grid_;
    int emptyRow_;
    int emptyCol_;

    // Localiza la posición actual del valor 'tile' (0 a 8) en la matriz.
    std::pair<int, int> findTile(int tile) const;

    // Localiza la posición objetivo de 'tile' según la matriz meta.
    std::pair<int, int> findGoalTile(const Grid& goal, int tile) const;

public:
    // Inicializa el tablero con una cuadrícula 3x3 dada y valida el espacio vacío (0).
    explicit Board(const Grid& initialGrid = {{
        {{1, 2, 3}},
        {{4, 5, 6}},
        {{7, 8, 0}}
    }});

    // Devuelve la cuadrícula actual.
    const Grid& getGrid() const;

    // Devuelve fila y columna del espacio vacío (0).
    std::pair<int, int> getEmptyPos() const;

    // Verifica si el tablero coincide con el estado meta.
    bool isGoal(const Grid& goal) const;

    // Comprueba si la pieza en (row, col) es adyacente al espacio vacío.
    bool canMoveTile(int row, int col) const;

    // Mueve la pieza en (row, col) hacia el espacio vacío si es legal.
    bool moveTile(int row, int col);

    // Genera un tablero aleatorio resoluble realizando 'shuffleMoves' movimientos válidos.
    void randomize(int shuffleMoves = 40);

    // Verifica si 'start' puede alcanzar 'goal' mediante movimientos legales (paridad de inversiones).
    static bool isSolvable(const Grid& start, const Grid& goal);

    // Calcula la heurística h(n) usando Distancia Manhattan respecto a 'goal'.
    int manhattanDistance(const Grid& goal) const;

    // Genera todos los estados sucesores alcanzables desde el tablero actual.
    std::vector<Board> getNeighbors() const;

    // Convierte el tablero a una clave compacta para estructuras de búsqueda.
    std::string toKey() const;
};

#endif
