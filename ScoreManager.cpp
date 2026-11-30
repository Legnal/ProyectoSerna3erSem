// ScoreManager.cpp
#include "ScoreManager.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <cctype>

ScoreManager::ScoreManager(const std::string& filePath) : filePath_(filePath) {
    loadFromFile();
}

std::string ScoreManager::sanitizeAlias(const std::string& rawAlias) {
    std::string clean;
    clean.reserve(rawAlias.size());
    for (char ch : rawAlias) {
        unsigned char uch = static_cast<unsigned char>(ch);
        if (!std::isspace(uch) && ch != '|') {
            clean.push_back(ch);
        }
    }
    if (clean.size() > 20) {
        clean.resize(20);
    }
    return clean;
}

std::string ScoreManager::currentDateString() {
    std::time_t now = std::time(nullptr);
    std::tm localTm{};
#if defined(_WIN32)
    localtime_s(&localTm, &now);
#else
    localtime_r(&now, &localTm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&localTm, "%Y-%m-%d");
    return oss.str();
}

void ScoreManager::sortDescending() {
    std::sort(entries_.begin(), entries_.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
        if (a.points != b.points) {
            return a.points > b.points;
        }
        return a.alias < b.alias;
    });
}

bool ScoreManager::loadFromFile() {
    entries_.clear();
    std::ifstream in(filePath_);
    if (!in.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream iss(line);
        ScoreEntry entry;
        if (iss >> entry.alias >> entry.points >> entry.date) {
            if (!entry.alias.empty() && entry.points >= 0) {
                entries_.push_back(entry);
            }
        }
    }

    sortDescending();
    return true;
}

bool ScoreManager::saveToFile() const {
    std::ofstream out(filePath_, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    for (const auto& e : entries_) {
        out << e.alias << " " << e.points << " " << e.date << "\n";
    }
    return out.good();
}

bool ScoreManager::addOrAccumulateScore(const std::string& rawAlias, int pointsToAdd) {
    const std::string alias = sanitizeAlias(rawAlias);
    if (alias.empty() || pointsToAdd < 0) {
        return false;
    }

    const std::string today = currentDateString();
    bool found = false;

    for (auto& entry : entries_) {
        if (entry.alias == alias) {
            entry.points += pointsToAdd;
            entry.date = today;
            found = true;
            break;
        }
    }

    if (!found) {
        entries_.push_back({alias, pointsToAdd, today});
    }

    sortDescending();
    return saveToFile();
}

const std::vector<ScoreEntry>& ScoreManager::getSortedScores() const {
    return entries_;
}
