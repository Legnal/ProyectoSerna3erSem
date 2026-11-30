
#include "Board.h"
#include <random>
#include <algorithm>
#include <cmath>
#include <stdexcept>

Board::Board(const Grid& initialGrid) : grid_(initialGrid), emptyRow_(2), emptyCol_(2) {
    int zeroCount = 0;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (grid_[r][c] < 0 || grid_[r][c] > 8) {
                throw std::invalid_argument("Las piezas del 8-puzzle deben estar entre 0 y 8.");
            }
            if (grid_[r][c] == 0) {
                emptyRow_ = r;
                emptyCol_ = c;
                ++zeroCount;
            }
        }
    }
    if (zeroCount != 1) {
        throw std::invalid_argument("El tablero debe contener exactamente un espacio vacío (0).");
    }
}

const Board::Grid& Board::getGrid() const {
    return grid_;
}

std::pair<int, int> Board::getEmptyPos() const {
    return {emptyRow_, emptyCol_};
}

bool Board::isGoal(const Grid& goal) const {
    return grid_ == goal;
}

std::pair<int, int> Board::findTile(int tile) const {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (grid_[r][c] == tile) {
                return {r, c};
            }
        }
    }
    return {-1, -1};
}

std::pair<int, int> Board::findGoalTile(const Grid& goal, int tile) const {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (goal[r][c] == tile) {
                return {r, c};
            }
        }
    }
    return {-1, -1};
}

bool Board::canMoveTile(int row, int col) const {
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        return false;
    }
    const int manhattanToEmpty = std::abs(row - emptyRow_) + std::abs(col - emptyCol_);
    return manhattanToEmpty == 1;
}

bool Board::moveTile(int row, int col) {
    if (!canMoveTile(row, col)) {
        return false;
    }
    grid_[emptyRow_][emptyCol_] = grid_[row][col];
    grid_[row][col] = 0;
    emptyRow_ = row;
    emptyCol_ = col;
    return true;
}

void Board::randomize(int shuffleMoves) {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    int prevEmptyR = -1;
    int prevEmptyC = -1;

    for (int step = 0; step < shuffleMoves; ++step) {
        std::vector<std::pair<int, int>> candidates;
        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};

        for (int i = 0; i < 4; ++i) {
            const int nr = emptyRow_ + dr[i];
            const int nc = emptyCol_ + dc[i];
            if (nr >= 0 && nr < 3 && nc >= 0 && nc < 3) {
                // Evita regresar inmediatamente al estado anterior para mezclar mejor.
                if (nr != prevEmptyR || nc != prevEmptyC) {
                    candidates.emplace_back(nr, nc);
                }
            }
        }

        if (candidates.empty()) {
            break;
        }

        std::uniform_int_distribution<std::size_t> dist(0, candidates.size() - 1);
        const auto chosen = candidates[dist(gen)];
        prevEmptyR = emptyRow_;
        prevEmptyC = emptyCol_;
        moveTile(chosen.first, chosen.second);
    }
}

bool Board::isSolvable(const Grid& start, const Grid& goal) {
    auto countInversions = [](const Grid& g) {
        std::vector<int> flat;
        flat.reserve(8);
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (g[r][c] != 0) {
                    flat.push_back(g[r][c]);
                }
            }
        }
        int inversions = 0;
        for (std::size_t i = 0; i < flat.size(); ++i) {
            for (std::size_t j = i + 1; j < flat.size(); ++j) {
                if (flat[i] > flat[j]) {
                    ++inversions;
                }
            }
        }
        return inversions;
    };

    // En el 8-puzzle (tablero 3x3), dos estados son alcanzables entre sí
    // si tienen la misma paridad de inversiones.
    return (countInversions(start) % 2) == (countInversions(goal) % 2);
}

int Board::manhattanDistance(const Grid& goal) const {
    int total = 0;
    for (int tile = 1; tile <= 8; ++tile) {
        const auto curr = findTile(tile);
        const auto target = findGoalTile(goal, tile);
        if (curr.first != -1 && target.first != -1) {
            total += std::abs(curr.first - target.first) + std::abs(curr.second - target.second);
        }
    }
    return total;
}

std::vector<Board> Board::getNeighbors() const {
    std::vector<Board> neighbors;
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    for (int i = 0; i < 4; ++i) {
        const int nr = emptyRow_ + dr[i];
        const int nc = emptyCol_ + dc[i];
        if (nr >= 0 && nr < 3 && nc >= 0 && nc < 3) {
            Board next = *this;
            next.moveTile(nr, nc);
            neighbors.push_back(next);
        }
    }
    return neighbors;
}

std::string Board::toKey() const {
    std::string key;
    key.reserve(9);
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            key.push_back(static_cast<char>('0' + grid_[r][c]));
        }
    }
    return key;
}
