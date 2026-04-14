#include "Ereaser.h"

Eraser::Eraser(Canvas& c, float s) : canvas(c), size(s) {
	previewShape.setRadius(size);
	previewShape.setFillColor(sf::Color(200, 200, 200, 100));
	previewShape.setOrigin(size, size);
}


void Eraser::handleEvent(sf::RenderWindow& window, sf::Event& event){
	if ((event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) || (event.type == sf::Event::MouseMoved && sf::Mouse::isButtonPressed(sf::Mouse::Left))) {
		sf::Vector2f pos = window.mapPixelToCoords(
		event.type == sf::Event::MouseMoved ? sf::Mouse::getPosition(window) : sf::Vector2i(event.mouseButton.x,event.mouseButton.y)
		);

		for (const auto& obj : canvas.getObjects()) {
			if (obj->contains(pos)) {
				canvas.removeObject(obj);
				break;
			}
		}
	}
}

void Eraser::draw(sf::RenderWindow& window) {
	sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
	sf::Vector2f worldPos = window.mapPixelToCoords(pixelPos);
	previewShape.setPosition(worldPos);
	window.draw(previewShape);
}

void Eraser::draw(sf::RenderTarget& target) {}


void Eraser::setSize(float s) {
	size = s;
}

bool Eraser::contains(const sf::Vector2f& point) const {
	return false; 
}

void Eraser::reset() {
	isDrawing = false;
}

