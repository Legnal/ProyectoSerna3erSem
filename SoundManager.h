
#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include <SFML/Audio.hpp>
#include <string>

class SoundManager {
private:
    sf::SoundBuffer moveBuffer_;
    sf::SoundBuffer winBuffer_;
    sf::Sound moveSound_;
    sf::Sound winSound_;
    bool enabled_;
    bool moveLoaded_;
    bool winLoaded_;

public:
    SoundManager();

    void loadEffects(const std::string& moveWavPath, const std::string& winWavPath);

    void playMove();
    void playWin();
    void setEnabled(bool enabled);
    bool isEnabled() const;
};

#endif