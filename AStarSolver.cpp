// AStarSolver.cpp
#include "AStarSolver.h"
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

namespace {
struct SearchNode {
    Board board;
    int g; // Costo real acumulado (profundidad).
    int h; // Heurística de Distancia Manhattan.
    int f; // Costo total estimado: f(n) = g(n) + h(n).

    int fCost() const { return f; }
};

struct CompareNode {
    bool operator()(const SearchNode& a, const SearchNode& b) const {
        if (a.f != b.f) {
            return a.f > b.f; // Menor f tiene mayor prioridad.
        }
        return a.h > b.h; // Desempate por menor h (más cerca de la meta).
    }
};
} // namespace

SolveResult AStarSolver::solve(const Board::Grid& start, const Board::Grid& goal, int maxNodes) const {
    SolveResult result;

    if (!Board::isSolvable(start, goal)) {
        return result;
    }

    Board startBoard(start);
    if (startBoard.isGoal(goal)) {
        result.found = true;
        result.path.push_back(start);
        return result;
    }

    std::priority_queue<SearchNode, std::vector<SearchNode>, CompareNode> openSet;
    std::unordered_map<std::string, int> bestG;
    std::unordered_map<std::string, std::string> cameFrom;
    std::unordered_map<std::string, Board::Grid> gridByKey;
    std::unordered_set<std::string> closedSet;

    const std::string startKey = startBoard.toKey();
    const int startH = startBoard.manhattanDistance(goal);
    openSet.push({startBoard, 0, startH, startH});
    bestG[startKey] = 0;
    gridByKey[startKey] = start;

    while (!openSet.empty() && result.nodesExpanded < maxNodes) {
        SearchNode currentNode = openSet.top();
        openSet.pop();

        const std::string currentKey = currentNode.board.toKey();
        if (closedSet.count(currentKey)) {
            continue;
        }
        closedSet.insert(currentKey);
        ++result.nodesExpanded;

        if (currentNode.board.isGoal(goal)) {
            std::vector<Board::Grid> reversedPath;
            std::string traceKey = currentKey;
            while (gridByKey.count(traceKey)) {
                reversedPath.push_back(gridByKey[traceKey]);
                if (traceKey == startKey) {
                    break;
                }
                auto it = cameFrom.find(traceKey);
                if (it == cameFrom.end()) {
                    break;
                }
                traceKey = it->second;
            }
            std::reverse(reversedPath.begin(), reversedPath.end());
            result.found = true;
            result.path = std::move(reversedPath);
            return result;
        }

        for (const Board& neighbor : currentNode.board.getNeighbors()) {
            const std::string neighborKey = neighbor.toKey();
            if (closedSet.count(neighborKey)) {
                continue;
            }

            const int tentativeG = currentNode.g + 1;
            auto prevGIt = bestG.find(neighborKey);
            if (prevGIt == bestG.end() || tentativeG < prevGIt->second) {
                bestG[neighborKey] = tentativeG;
                cameFrom[neighborKey] = currentKey;
                gridByKey[neighborKey] = neighbor.getGrid();

                const int h = neighbor.manhattanDistance(goal);
                openSet.push({neighbor, tentativeG, h, tentativeG + h});
            }
        }
    }

    return result;
}

std::pair<bool, Board::Grid> AStarSolver::suggestNextMove(const Board::Grid& current,
                                                          const Board::Grid& goal,
                                                          int maxDepth,
                                                          int maxNodes) const {
    Board currentBoard(current);
    if (currentBoard.isGoal(goal) || !Board::isSolvable(current, goal)) {
        return {false, current};
    }

    std::priority_queue<SearchNode, std::vector<SearchNode>, CompareNode> openSet;
    std::unordered_map<std::string, int> bestG;
    std::unordered_map<std::string, Board::Grid> firstStepFromRoot;
    std::unordered_set<std::string> visited;

    const std::string rootKey = currentBoard.toKey();
    const int rootH = currentBoard.manhattanDistance(goal);
    openSet.push({currentBoard, 0, rootH, rootH});
    bestG[rootKey] = 0;

    Board::Grid bestCandidate = current;
    int bestHeuristic = rootH;
    int bestF = rootH;
    bool hasCandidate = false;
    int expanded = 0;

    while (!openSet.empty() && expanded < maxNodes) {
        SearchNode node = openSet.top();
        openSet.pop();

        const std::string key = node.board.toKey();
        if (visited.count(key)) {
            continue;
        }
        visited.insert(key);
        ++expanded;

        if (node.g > 0) {
            auto stepIt = firstStepFromRoot.find(key);
            if (stepIt != firstStepFromRoot.end()) {
                if (node.board.isGoal(goal)) {
                    return {true, stepIt->second};
                }
                if (!hasCandidate || node.h < bestHeuristic || (node.h == bestHeuristic && node.f < bestF)) {
                    bestCandidate = stepIt->second;
                    bestHeuristic = node.h;
                    bestF = node.f;
                    hasCandidate = true;
                }
            }
        }

        if (node.g >= maxDepth) {
            continue;
        }

        for (const Board& neighbor : node.board.getNeighbors()) {
            const std::string nKey = neighbor.toKey();
            if (visited.count(nKey)) {
                continue;
            }
            const int tentativeG = node.g + 1;
            auto gIt = bestG.find(nKey);
            if (gIt == bestG.end() || tentativeG < gIt->second) {
                bestG[nKey] = tentativeG;
                if (node.g == 0) {
                    firstStepFromRoot[nKey] = neighbor.getGrid();
                } else {
                    auto parentStep = firstStepFromRoot.find(key);
                    if (parentStep != firstStepFromRoot.end()) {
                        firstStepFromRoot[nKey] = parentStep->second;
                    }
                }
                const int h = neighbor.manhattanDistance(goal);
                openSet.push({neighbor, tentativeG, h, tentativeG + h});
            }
        }
    }

    if (hasCandidate && bestHeuristic < rootH) {
        return {true, bestCandidate};
    }

    const SolveResult fullSolution = solve(current, goal, 100000);
    if (fullSolution.found && fullSolution.path.size() >= 2) {
        return {true, fullSolution.path[1]};
    }
    
    const auto directNeighbors = currentBoard.getNeighbors();
    if (directNeighbors.empty()) {
        return {false, current};
    }
    auto bestDirect = std::min_element(directNeighbors.begin(), directNeighbors.end(),
        [&goal](const Board& a, const Board& b) {
            return a.manhattanDistance(goal) < b.manhattanDistance(goal);
        });
    return {true, bestDirect->getGrid()};
}
