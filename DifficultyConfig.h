
#ifndef DIFFICULTY_CONFIG_H
#define DIFFICULTY_CONFIG_H

enum class GameLevel{
    Level1_Classic,
    Level2_Challenge
};

struct LevelRules{
    int shuffleMoves;
    int maxSuggestionDepth;
    int maxSolveNodes;
    int basePointsPerMove;
};

// Devuelve las reglas operativas correspondientes al nivel seleccionado
inline LevelRules getLevelRules(GameLevel level){
    if (level == GameLevel::Level1_Classic){
        return {25, 8, 40000, 100};
    }
    return {50, 5, 60000, 150};
}

#endif