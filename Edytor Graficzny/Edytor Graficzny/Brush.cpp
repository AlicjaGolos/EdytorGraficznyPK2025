#include "Brush.h"

Brush::Brush(Canvas* can, sf::Color c, float t) : canvas(can){
    setColor(c);
    setThickness(t);
}

void Brush::handleEvent(sf::RenderWindow& window, sf::Event& event) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = true;
        lastPoint = window.mapPixelToCoords({ event.mouseButton.x, event.mouseButton.y });
        currentStroke.clear(); 
    }
    else if (event.type == sf::Event::MouseMoved && isDrawing) {
        sf::Vector2f currentPoint = window.mapPixelToCoords({ event.mouseMove.x, event.mouseMove.y });
        sf::Vector2f direction = currentPoint - lastPoint;
        float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

        if (distance > 0.f) {
            int steps = std::max(1, static_cast<int>(distance / (thickness / 8.f)));
            for (int i = 0; i <= steps; i++) {
                float t = static_cast<float>(i) / static_cast<float>(steps);
                sf::Vector2f point = lastPoint + direction * t;

                sf::CircleShape dot(thickness / 2.f);
                dot.setFillColor(color);
                dot.setOrigin(thickness / 2.f,thickness / 2.f );
                dot.setPosition(point);
                currentStroke.push_back(dot);
            }
            lastPoint = currentPoint;
        }
    }
    else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = false;
        if (!currentStroke.empty() && canvas) {
            auto copy = std::make_shared<Brush>(*this);
            copy->strokes = currentStroke;
            canvas->addObject(copy);
        }
        currentStroke.clear(); 
    }
}

void Brush::draw(sf::RenderTarget& window) {
    for (const auto& segment : strokes) {
        window.draw(segment);
    }

    if (isDrawing) {
        for (const auto& segment : currentStroke) {
            window.draw(segment);
        }
    }
}

bool Brush::contains(const sf::Vector2f& point) const {
    for (const auto& segment : strokes) {
        if (segment.getGlobalBounds().contains(point)) {
            return true;
        }
    }
    return false;
}

void Brush::reset() {
    isDrawing = false;
    currentStroke.clear();
    strokes.clear();
}
