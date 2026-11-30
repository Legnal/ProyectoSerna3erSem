
#ifndef ASTAR_SOLVER_H
#define ASTAR_SOLVER_H

#include "Board.h"
#include <vector>
#include <utility>

struct SolveResult {
    bool found = false;
    std::vector<Board::Grid> path; // Incluye el estado inicial en path[0] hasta la meta.
    int nodesExpanded = 0;
};

class AStarSolver {
public:
    // Calcula la solución completa desde 'start' hasta 'goal' usando f(n) = g(n) + h(n).
    SolveResult solve(const Board::Grid& start, const Board::Grid& goal, int maxNodes = 50000) const;

    // Sugiere el siguiente tablero a partir de 'current' controlando la profundidad máxima del árbol.
    // Devuelve {true, nextGrid} si encuentra un buen movimiento, o {false, current} si no hay sugerencia.
    std::pair<bool, Board::Grid> suggestNextMove(const Board::Grid& current,
                                                 const Board::Grid& goal,
                                                 int maxDepth = 7,
                                                 int maxNodes = 25000) const;
};

#endif
