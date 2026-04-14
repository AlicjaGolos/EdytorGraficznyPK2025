#include "Ellipse.h"

Ellipse::Ellipse(Canvas* can, sf::Color c, float t, sf::Color i) : canvas(can){
	color = c;
	thickness = t;
	fillColor = i;

	previewEllipse.setPointCount(pointCount);
	previewEllipse.setOutlineColor(color);
	previewEllipse.setOutlineThickness(thickness);
	previewEllipse.setFillColor(fillColor);
}

void Ellipse::handleEvent(sf::RenderWindow& window, sf::Event& event) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = true;
        startPoint = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
    }

    else if (event.type == sf::Event::MouseMoved) {
        if (!isDrawing && sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
            isDrawing = true;
            startPoint = sf::Vector2f(event.mouseMove.x, event.mouseMove.y);
        }
        if (isDrawing) {
            sf::Vector2f current(event.mouseMove.x, event.mouseMove.y);
            sf::Vector2f size = current - startPoint;

            sf::Vector2f center = startPoint + size / 2.f;
            float radiusX = std::abs(size.x) / 2.f;
            float radiusY = std::abs(size.y) / 2.f;

            previewEllipse.setPointCount(pointCount);
            for (int i = 0; i < pointCount; i++) {
                float angle = i * 2 * 3.14159f / pointCount;
                float x = radiusX * std::cos(angle);
                float y = radiusY * std::sin(angle);
                previewEllipse.setPoint(i, sf::Vector2f(x,y));
            }

            previewEllipse.setPosition(center);
            previewEllipse.setOutlineColor(color);
            previewEllipse.setOutlineThickness(thickness);
            previewEllipse.setFillColor(fillColor);
        }
    }
    else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = false;
        if (canvas) {
            auto copy = std::make_shared<Ellipse>(*this);
            copy->ellipses = { previewEllipse };
            canvas->addObject(copy);
        }
        previewEllipse.setPointCount(0);
    }
}


void Ellipse::draw(sf::RenderTarget& window) {
    for (const auto& e : ellipses) {
        window.draw(e);
    }
    if (isDrawing) {
        window.draw(previewEllipse);
    }
}

bool Ellipse::contains(const sf::Vector2f& point) const {
    for (const auto& e : ellipses) {
        if (e.getPointCount() < 3) continue;

        sf::Transform transform = e.getTransform();
        sf::Vector2f center = transform.transformPoint(0.f,0.f); 
        float a = 0.f, b = 0.f;

        for (int i = 0; i < pointCount; ++i) {
            sf::Vector2f p = transform.transformPoint(e.getPoint(i));
            a = std::max(a, std::abs(p.x-center.x));
            b = std::max(b, std::abs(p.y-center.y));
        }

        float dx = point.x - center.x;
        float dy = point.y - center.y;

        float eq = (dx * dx) / (a * a) + (dy * dy) / (b * b);

        if (fillColor != sf::Color::Transparent) {
            if (eq <= 1.f) return true;
        }
        else {
            float outline = std::abs(e.getOutlineThickness());
            float tolerance = 3.f*outline / std::max(a, b);
            if (eq <= 1.f && eq >= 1.f - tolerance) {
                return true;
            }
        }
    }
    return false;
}

void Ellipse::reset() {
    isDrawing = false;
    ellipses.clear();
}
