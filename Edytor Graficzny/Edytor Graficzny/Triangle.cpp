#include "Triangle.h"

Triangle::Triangle(Canvas* can, sf::Color c, float t, sf::Color i): canvas(can){
    setColor(c);
    setThickness(t);
    setFillColor(i);

	previewTriangle.setPointCount(3);
	previewTriangle.setOutlineColor(color);
	previewTriangle.setOutlineThickness(thickness);
	previewTriangle.setFillColor(fillColor);
}

void Triangle::handleEvent(sf::RenderWindow& window, sf::Event& event) {
    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = true;
        startPoint = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
    }
    else if (event.type == sf::Event::MouseMoved && isDrawing) {
        sf::Vector2f endPoint(event.mouseMove.x, event.mouseMove.y);
        sf::Vector2f mid = (startPoint + endPoint) * 0.5f;
        float dx = endPoint.x - startPoint.x;
        float dy = endPoint.y - startPoint.y;

        sf::Vector2f top(mid.x, startPoint.y - std::abs(dy));
        sf::Vector2f left(startPoint.x, startPoint.y);
        sf::Vector2f right(endPoint.x, startPoint.y);

        previewTriangle.setPoint(0, top);
        previewTriangle.setPoint(1, right);
        previewTriangle.setPoint(2, left);
        previewTriangle.setOutlineColor(color);
        previewTriangle.setOutlineThickness(thickness);
        previewTriangle.setFillColor(fillColor);
    }
    else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        isDrawing = false;
        if (canvas) {
            auto copy = std::make_shared<Triangle>(*this);
            copy->triangles = { previewTriangle };
            canvas->addObject(copy);
        }
    }
}

void Triangle::draw(sf::RenderTarget& window) {
    for (const auto& t : triangles) {
        window.draw(t);
    }

    if (isDrawing) {
        window.draw(previewTriangle);
    }
}

static bool pointInTriangle(const sf::Vector2f& pt, const sf::Vector2f& a, const sf::Vector2f& b, const sf::Vector2f& c){
    sf::Vector2f v0 = c - a; //bok ac
    sf::Vector2f v1 = b - a; //bok ab
    sf::Vector2f v2 = pt - a; //wektor od a do kliknietego punktu

    float d00 = v0.x * v0.x + v0.y * v0.y;
    float d01 = v0.x * v1.x + v0.y * v1.y;
    float d11 = v1.x * v1.x + v1.y * v1.y;
    float d20 = v2.x * v0.x + v2.y * v0.y;
    float d21 = v2.x * v1.x + v2.y * v1.y;

    float denom = d00 * d11 - d01 * d01;
    if (denom == 0.f) {
        return false;
    }

    float v = (d11 * d20 - d01 * d21) / denom;
    float w = (d00 * d21 - d01 * d20) / denom;
    float u = 1.f - v - w;

    return (u >= 0) && (v >= 0) && (w >= 0);
}

bool Triangle::contains(const sf::Vector2f& point) const{
    for (const auto& t : triangles) {
        sf::Vector2f p0 = t.getPoint(0);
        sf::Vector2f p1 = t.getPoint(1);
        sf::Vector2f p2 = t.getPoint(2);

        if (fillColor != sf::Color::Transparent) {
            if (pointInTriangle(point, p0, p1, p2))
                return true;
        }
        else {
            float threshold = std::abs(t.getOutlineThickness());
            auto pointLineDist = [](sf::Vector2f a, sf::Vector2f b, sf::Vector2f p) {
                float A = p.x - a.x;
                float B = p.y - a.y;
                float C = b.x - a.x;
                float D = b.y - a.y;

                float dot = A * C + B * D;
                float len_sq = C * C + D * D;
                float param = len_sq != 0 ? dot / len_sq : -1;

                sf::Vector2f proj;
                if (param < 0) proj = a;
                else if (param > 1) proj = b;
                else proj = a + param * (b - a);

                float dx = p.x - proj.x;
                float dy = p.y - proj.y;
                return std::sqrt(dx * dx + dy * dy);
                };

            if (pointLineDist(p0, p1, point) <= threshold ||
                pointLineDist(p1, p2, point) <= threshold ||
                pointLineDist(p2, p0, point) <= threshold) {
                return true;
            }
        }
    }
    return false;
}

void Triangle::reset() {
    isDrawing = false;
    triangles.clear();
}

