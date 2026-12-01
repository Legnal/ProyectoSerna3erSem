#ifndef UI_HELPERS_H
#define UI_HELPERS_H

#include <SFML/Graphics.hpp>
#include <string>

// Dibuja un texto centrado en el punto 'center'
inline void drawCenteredText(sf::RenderWindow& window,
                             const sf::Font& font,
                             const std::string& content,
                             unsigned int size,
                             sf::Color color,
                             sf::Vector2f center) {
    sf::Text text(font, content, size);
    text.setFillColor(color);
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.0f,
                    bounds.position.y + bounds.size.y / 2.0f});
    text.setPosition(center);
    window.draw(text);
}

// Dibuja un boton rectangular con su etiqueta centrada
inline void drawButton(sf::RenderWindow& window,
                       const sf::Font& font,
                       const sf::FloatRect& bounds,
                       const std::string& label,
                       sf::Color fill,
                       unsigned int textSize = 18) {
    sf::RectangleShape rect(bounds.size);
    rect.setPosition(bounds.position);
    rect.setFillColor(fill);
    rect.setOutlineThickness(1.5f);
    rect.setOutlineColor(sf::Color(255, 255, 255, 60));
    window.draw(rect);

    drawCenteredText(window, font, label, textSize, sf::Color::White,
                     {bounds.position.x + bounds.size.x / 2.0f,
                      bounds.position.y + bounds.size.y / 2.0f});
}

#endif
