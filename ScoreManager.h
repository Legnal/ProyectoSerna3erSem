// ScoreManager.h
#ifndef SCORE_MANAGER_H
#define SCORE_MANAGER_H

#include <string>
#include <vector>

struct ScoreEntry {
    std::string alias;
    int points = 0;
    std::string date; // Formato YYYY-MM-DD
};

class ScoreManager {
private:
    std::string filePath_;
    std::vector<ScoreEntry> entries_;

    // Sanitiza el alias para evitar espacios o caracteres que rompan el archivo de texto.
    static std::string sanitizeAlias(const std::string& rawAlias);

    // Obtiene la fecha actual del sistema en formato YYYY-MM-DD.
    static std::string currentDateString();

    // Ordena el vector de puntuaciones de mayor a menor.
    void sortDescending();

public:
    // Inicializa el gestor y carga los registros existentes desde 'filePath'.
    explicit ScoreManager(const std::string& filePath = "scores.txt");

    // Carga las puntuaciones desde disco; devuelve false si no existe o no se puede abrir.
    bool loadFromFile();

    // Guarda todas las puntuaciones actuales en disco; devuelve false si falla la escritura.
    bool saveToFile() const;

    // Registra o acumula puntos para 'alias' con la fecha actual y guarda en archivo.
    // Devuelve false si el alias está vacío o los puntos son negativos.
    bool addOrAccumulateScore(const std::string& rawAlias, int pointsToAdd);

    // Devuelve la lista de puntuaciones ordenada de mayor a menor.
    const std::vector<ScoreEntry>& getSortedScores() const;
};

#endif
