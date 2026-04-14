#include "Line.h"

Line::Line(Canvas* can, sf::Color c, float t) : canvas(can) {
    setColor(c);
    setThickness(t);
    previewLine.setFillColor(color);
}

void Line::handleEvent(sf::RenderWindow& window, sf::Event& event) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = true;
        startPoint = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
        previewLine.setSize({ 0.f, thickness });
        previewLine.setPosition(startPoint);
    }
    else if (event.type == sf::Event::MouseMoved && isDrawing) {
        sf::Vector2f current(event.mouseMove.x, event.mouseMove.y);
        sf::Vector2f direction = current - startPoint;
        float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        float angle = std::atan2(direction.y, direction.x) * 180.f / 3.14159f;

        previewLine.setSize({ length, thickness });
        previewLine.setOrigin(0.f, thickness / 2.f);
        previewLine.setRotation(angle);
        previewLine.setPosition(startPoint);
        previewLine.setFillColor(color);
    }
    else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = false;
        if (canvas) {
            auto copy = std::make_shared<Line>(*this);
            copy->lines = { previewLine };
            canvas->addObject(copy);
        }
        previewLine.setSize({ 0.f, thickness });
    }
}

void Line::draw(sf::RenderTarget& window) {
    for (const auto& l : lines) {
        window.draw(l);
    }

    if (isDrawing) {
        window.draw(previewLine);
    }
}

bool Line::contains(const sf::Vector2f& point) const {
    for (const auto& segment : lines) {
        if (segment.getGlobalBounds().contains(point)) {
            return true;
        }
    }
    return false;
}

void Line::reset() {
    isDrawing = false;
    lines.clear();
}
