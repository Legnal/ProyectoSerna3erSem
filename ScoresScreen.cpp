#include "ScoresScreen.h"
#include "UiHelpers.h"
#include <algorithm>

ScoresScreen::ScoresScreen(const sf::Font& font, ScoreManager& scoreManager)
    : font_(font),
      scoreManager_(scoreManager),
      scrollOffset_(0),
      backBtnBounds_({250.0f, 530.0f}, {300.0f, 48.0f}) {
    scoreManager_.loadFromFile();
}

void ScoresScreen::scrollBy(int rowsDelta) {
    const std::size_t total = scoreManager_.getSortedScores().size();
    const std::size_t maxOffset = total > kVisibleRows ? total - kVisibleRows : 0;
    const long long target = static_cast<long long>(scrollOffset_) + rowsDelta;
    scrollOffset_ = static_cast<std::size_t>(
        std::clamp<long long>(target, 0, static_cast<long long>(maxOffset)));
}

void ScoresScreen::handleEvent(const sf::Event& event, const sf::RenderWindow& window, ScreenId& nextScreen) {
    if (const auto* wheel = event.getIf<sf::Event::MouseWheelScrolled>()) {
        scrollBy(wheel->delta > 0 ? -1 : 1);
        return;
    }
    if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Up) {
            scrollBy(-1);
        } else if (key->code == sf::Keyboard::Key::Down) {
            scrollBy(1);
        } else if (key->code == sf::Keyboard::Key::Escape) {
            nextScreen = ScreenId::MainMenu;
        }
        return;
    }

    const auto* mousePress = event.getIf<sf::Event::MouseButtonPressed>();
    if (!mousePress || mousePress->button != sf::Mouse::Button::Left) {
        return;
    }
    const sf::Vector2f mousePos = window.mapPixelToCoords(mousePress->position);
    if (backBtnBounds_.contains(mousePos)) {
        nextScreen = ScreenId::MainMenu;
    }
}

void ScoresScreen::update(float, ScreenId&) {}

void ScoresScreen::render(sf::RenderWindow& window) {
    drawCenteredText(window, font_, "Puntuaciones (mayor a menor)", 30,
                     sf::Color(225, 232, 245), {400.0f, 45.0f});

    auto drawCell = [&](const std::string& content, float x, float y, sf::Color color) {
        sf::Text t(font_, content, 19);
        t.setFillColor(color);
        t.setPosition({x, y});
        window.draw(t);
    };

    const sf::Color headerColor(140, 210, 255);
    drawCell("#", 90.0f, 100.0f, headerColor);
    drawCell("Jugador", 150.0f, 100.0f, headerColor);
    drawCell("Puntos", 430.0f, 100.0f, headerColor);
    drawCell("Fecha", 570.0f, 100.0f, headerColor);

    const auto& scores = scoreManager_.getSortedScores();
    if (scores.empty()) {
        drawCenteredText(window, font_, "Aun no hay puntuaciones. Resuelve un puzzle en modo manual.",
                         18, sf::Color(170, 180, 200), {400.0f, 280.0f});
    }

    const std::size_t end = std::min(scores.size(), scrollOffset_ + kVisibleRows);
    float y = 140.0f;
    for (std::size_t i = scrollOffset_; i < end; ++i) {
        const sf::Color rowColor = (i % 2 == 0) ? sf::Color(225, 232, 245) : sf::Color(190, 200, 220);
        drawCell(std::to_string(i + 1), 90.0f, y, rowColor);
        drawCell(scores[i].alias, 150.0f, y, rowColor);
        drawCell(std::to_string(scores[i].points), 430.0f, y, rowColor);
        drawCell(scores[i].date, 570.0f, y, rowColor);
        y += 36.0f;
    }

    if (!scores.empty()) {
        drawCenteredText(window, font_,
                         "Mostrando " + std::to_string(scrollOffset_ + 1) + "-" + std::to_string(end) +
                         " de " + std::to_string(scores.size()) + " (rueda del raton o flechas)",
                         14, sf::Color(170, 180, 200), {400.0f, 505.0f});
    }

    drawButton(window, font_, backBtnBounds_, "Volver al menu", sf::Color(120, 55, 65));
}
