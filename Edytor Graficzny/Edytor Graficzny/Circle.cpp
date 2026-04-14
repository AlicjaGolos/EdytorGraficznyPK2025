#include "Circle.h"

Circle::Circle(Canvas* can, sf::Color c, float t, sf::Color i) : canvas(can) {
    setColor(c);
    setThickness(t);
    setFillColor(i);
	previewCircle.setFillColor(i);
    previewCircle.setOutlineColor(c);
    previewCircle.setOutlineThickness(t);
}

void Circle::handleEvent(sf::RenderWindow& window, sf::Event& event) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = true;
        startPoint = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
        previewCircle.setPosition(startPoint);
        previewCircle.setOrigin(0, 0);
        previewCircle.setRadius(0);
    }
    else if (event.type == sf::Event::MouseMoved && isDrawing) {
        sf::Vector2f current(event.mouseMove.x, event.mouseMove.y);
        float dx = current.x - startPoint.x;
        float dy = current.y - startPoint.y;
        float radius = std::sqrt(dx * dx + dy * dy);

        previewCircle.setRadius(radius);
        previewCircle.setOrigin(radius, radius);
        previewCircle.setPosition(startPoint);
        previewCircle.setOutlineColor(color);
        previewCircle.setOutlineThickness(thickness);
        previewCircle.setFillColor(fillColor);
    }
    else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = false;
        if (canvas) {
            auto copy = std::make_shared<Circle>(*this);
            copy->circles = { previewCircle };  
            canvas->addObject(copy);
        }
        previewCircle.setRadius(0);
    }
}

void Circle::draw(sf::RenderTarget& window) {
    for (const auto& c : circles) {
        window.draw(c);
    }
    if (isDrawing) {
        window.draw(previewCircle);
    }
}

bool Circle::contains(const sf::Vector2f& point) const {
    for (const auto& c : circles) {
        sf::Vector2f center = c.getPosition();
        float radius = c.getRadius();
        float distance = std::sqrt(std::pow(point.x - center.x, 2) + std::pow(point.y - center.y, 2));

        if (c.getFillColor() != sf::Color::Transparent) {
            if (distance <= radius) {
                return true;
            }
        }
        else {
            float halfOutline = std::abs(c.getOutlineThickness()) / 2.f;
            if (distance >= radius - halfOutline && distance <= radius + halfOutline) {
                return true;
            }
        }
    }
    return false;
}

void Circle::reset() {
    isDrawing = false;
    previewCircle.setRadius(0);
    circles.clear();
}
