
#include "SoundManager.h"
#include <iostream>

SoundManager::SoundManager()
    : enabled_(true), moveLoaded_(false), winLoaded_(false) {}

void SoundManager::loadEffects(const std::string& moveWavPath, const std::string& winWavPath) {
    moveLoaded_ = moveBuffer_.loadFromFile(moveWavPath);
    if (moveLoaded_) {
        moveSound_.emplace(moveBuffer_);
    } else {
        std::cerr << "Aviso: no se pudo cargar el sonido: " << moveWavPath << "\n";
    }

    winLoaded_ = winBuffer_.loadFromFile(winWavPath);
    if (winLoaded_) {
        winSound_.emplace(winBuffer_);
    } else {
        std::cerr << "Aviso: no se pudo cargar el sonido: " << winWavPath << "\n";
    }
}

void SoundManager::playMove() {
    if (enabled_ && moveLoaded_ && moveSound_.has_value()) {
        moveSound_->play();
    }
}

void SoundManager::playWin() {
    if (enabled_ && winLoaded_ && winSound_.has_value()) {
        winSound_->play();
    }
}

void SoundManager::setEnabled(bool enabled) {
    enabled_ = enabled;
}

bool SoundManager::isEnabled() const {
    return enabled_;
}