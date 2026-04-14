#include "Rectangle.h"

Rectangle::Rectangle(Canvas* can, sf::Color c, float t, sf::Color i): canvas(can){
    setColor(c);
    setThickness(t);
    setFillColor(i);

	previewRect.setOutlineColor(c);
	previewRect.setOutlineThickness(t);
	previewRect.setFillColor(i);
}

void Rectangle::handleEvent(sf::RenderWindow& window, sf::Event& event) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = true;
        startPoint = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
        previewRect.setSize({ 0.f, 0.f });
    }
    else if (event.type == sf::Event::MouseMoved && isDrawing) {
        sf::Vector2f current(event.mouseMove.x, event.mouseMove.y);
        sf::Vector2f size = current - startPoint;

        previewRect.setPosition(startPoint);
        previewRect.setSize(size);
        previewRect.setOutlineColor(color);
        previewRect.setOutlineThickness(thickness);
        previewRect.setFillColor(fillColor);
    }
    else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = false;
        if (canvas) {
            auto copy = std::make_shared<Rectangle>(*this);
            copy->rectangles = { previewRect };
            canvas->addObject(copy);
        }
        previewRect.setSize({ 0.f, 0.f });
    }
}

void Rectangle::draw(sf::RenderTarget& window) {
    for (const auto& r : rectangles) {
        window.draw(r);
    }

    if (isDrawing) {
        window.draw(previewRect);
    }
}

bool Rectangle::contains(const sf::Vector2f& point) const {
    for (const auto& r : rectangles) {
        sf::FloatRect bounds = r.getGlobalBounds();

        if (fillColor != sf::Color::Transparent) {
            if (bounds.contains(point)) {
                return true;
            }
        }
        else {
            float left = bounds.left;
            float top = bounds.top;
            float right = left + bounds.width;
            float bottom = top + bounds.height;

            float thicknessHalf = std::abs(r.getOutlineThickness()) / 2.f;
            sf::FloatRect inner = bounds;

            inner.left += thicknessHalf;
            inner.top += thicknessHalf;
            inner.width -= thicknessHalf * 2.f;
            inner.height -= thicknessHalf * 2.f;

            bool insideOuter = bounds.contains(point);
            bool insideInner = inner.contains(point);


            if (insideOuter && !insideInner) {
                return true;
            }
        }
    }
    return false;
}

void Rectangle::reset() {
    isDrawing = false;
    rectangles.clear();
}
