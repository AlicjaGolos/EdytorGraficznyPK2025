#include "Square.h"

Square::Square(Canvas* can, sf::Color c, float t, sf::Color i) : Rectangle(can, c, t, i) {
}

void Square::handleEvent(sf::RenderWindow& window, sf::Event& event) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = true;
        startPoint = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
        previewRect.setSize({ 0.f, 0.f });
    }
    else if (event.type == sf::Event::MouseMoved && isDrawing) {
        sf::Vector2f current(event.mouseMove.x, event.mouseMove.y);
        sf::Vector2f delta = current - startPoint;
        float side = std::min(std::abs(delta.x), std::abs(delta.y));

        sf::Vector2f size(
            delta.x < 0 ? -side : side,
            delta.y < 0 ? -side : side
        );

        previewRect.setPosition(startPoint);
        previewRect.setSize(size);
        previewRect.setOutlineColor(color);
        previewRect.setOutlineThickness(thickness);
        previewRect.setFillColor(fillColor);
    }
    else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = false;
        if (canvas) {
            auto copy = std::make_shared<Square>(*this);
            copy->rectangles = { previewRect };
            canvas->addObject(copy);
        }
        previewRect.setSize({ 0.f, 0.f });
    }
}

void Square::draw(sf::RenderTarget& window) {
    for (const auto& r : rectangles) {
        window.draw(r);
    }

    if (isDrawing) {
        window.draw(previewRect);
    }
}

void Square::reset() {
    isDrawing = false;
    rectangles.clear();
}
