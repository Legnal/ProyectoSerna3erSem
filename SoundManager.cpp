
#include "SoundManager.h"

SoundManager::SoundManager()
    : enabled_(true), moveLoaded_(false), winLoaded_(false) {
    moveSound_.setBuffer(moveBuffer_);
    winSound_.setBuffer(winBuffer_);
}

void SoundManager::loadEffects(const std::string& moveWavPath, const std::string& winWavPath) {
    moveLoaded_ = moveBuffer_.loadFromFile(moveWavPath);
    if (moveLoaded_) {
        moveSound_.setBuffer(moveBuffer_);
    }

    winLoaded_ = winBuffer_.loadFromFile(winWavPath);
    if (winLoaded_) {
        winSound_.setBuffer(winBuffer_);
    }
}

void SoundManager::playMove() {
    if (enabled_ && moveLoaded_) {
        moveSound_.play();
    }
}

void SoundManager::playWin() {
    if (enabled_ && winLoaded_) {
        winSound_.play();
    }
}

void SoundManager::setEnabled(bool enabled) {
    enabled_ = enabled;
}

bool SoundManager::isEnabled() const {
    return enabled_;
}