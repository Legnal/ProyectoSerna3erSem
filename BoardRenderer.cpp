
#include "BoardRenderer.h"

BoardRenderer::BoardRenderer(float originX, float originY, float tileSize, float gap)
    : originX_(originX), originY_(originY), tileSize_(tileSize), gap_(gap) {}

std::pair<int, int> BoardRenderer::pixelToCell(float x, float y) const {
    const float totalSpan = 3.0f * tileSize_ + 2.0f * gap_;
    if (x < originX_ || x > originX_ + totalSpan || y < originY_ || y > originY_ + totalSpan) {
        return {-1, -1};
    }

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            const float left = originX_ + c * (tileSize_ + gap_);
            const float top = originY_ + r * (tileSize_ + gap_);
            if (x >= left && x <= left + tileSize_ && y >= top && y <= top + tileSize_) {
                return {r, c};
            }
        }
    }
    return {-1, -1};
}

void BoardRenderer::draw(sf::RenderWindow& window,
                         const Board& board,
                         const sf::Font& font,
                         bool highlightMovable) const {
    const auto& grid = board.getGrid();
    const float panelSize = 3.0f * tileSize_ + 4.0f * gap_;

    sf::RectangleShape frame({panelSize, panelSize});
    frame.setPosition(originX_ - gap_, originY_ - gap_);
    frame.setFillColor(sf::Color(30, 35, 48));
    frame.setOutlineThickness(2.0f);
    frame.setOutlineColor(sf::Color(70, 82, 110));
    window.draw(frame);

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            const int value = grid[r][c];
            const float left = originX_ + c * (tileSize_ + gap_);
            const float top = originY_ + r * (tileSize_ + gap_);

            sf::RectangleShape cell({tileSize_, tileSize_});
            cell.setPosition(left, top);

            if (value == 0) {
                cell.setFillColor(sf::Color(20, 24, 34));
                cell.setOutlineThickness(1.0f);
                cell.setOutlineColor(sf::Color(45, 52, 70));
                window.draw(cell);
                continue;
            }

            const bool movable = board.canMoveTile(r, c);
            cell.setFillColor(movable ? sf::Color(58, 120, 210) : sf::Color(46, 56, 78));
            cell.setOutlineThickness(highlightMovable && movable ? 3.0f : 1.5f);
            cell.setOutlineColor(highlightMovable && movable ? sf::Color(140, 210, 255) : sf::Color(90, 105, 140));
            window.draw(cell);

            sf::Text label;
            label.setFont(font);
            label.setString(std::to_string(value));
            label.setCharacterSize(static_cast<unsigned int>(tileSize_ * 0.42f));
            label.setFillColor(sf::Color::White);

            const sf::FloatRect bounds = label.getLocalBounds();
            label.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
            label.setPosition(left + tileSize_ / 2.0f, top + tileSize_ / 2.0f);
            window.draw(label);
        }
    }
}