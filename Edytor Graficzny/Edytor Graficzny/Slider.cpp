#include "Slider.h"

Slider::Slider(const sf::Vector2f& position, float min, float max, float initial, const std::string& text) : minValue(min), maxValue(max), currentValue(initial){
	
	shape.setSize(sf::Vector2f(260.f, 60.f));
	shape.setFillColor(sf::Color(220, 220, 220));
	shape.setOutlineColor(sf::Color::Black);
	shape.setOutlineThickness(1.f);
	shape.setPosition(position);
	
	bar.setSize(sf::Vector2f(200, 6));
	bar.setFillColor(sf::Color(180, 180, 180));
	bar.setPosition(shape.getPosition().x + 10, shape.getPosition().y + 35);

	handle.setRadius(10.f);
	handle.setOrigin(handle.getRadius(), handle.getRadius());
	handle.setFillColor(sf::Color(100, 100, 250));

	font.loadFromFile("ARIAL.TTF");
	label.setFont(font);
	label.setString(text);
	label.setCharacterSize(16);
	label.setFillColor(sf::Color::Black);
	label.setPosition(shape.getPosition().x + 10, shape.getPosition().y + 5);

	setValue(currentValue);
}


void Slider::draw(sf::RenderWindow& window){
	window.draw(shape);
	window.draw(label);
	window.draw(bar);
	window.draw(handle);
}


void Slider::handleEvent(const sf::Event& event, const sf::RenderWindow& window){
	sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

	if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left && handle.getGlobalBounds().contains(mousePos)) {
		isDragging = true;
	}

	if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left && bar.getGlobalBounds().contains(mousePos)) {
		float x = std::clamp(mousePos.x, bar.getPosition().x, bar.getPosition().x + bar.getSize().x);
		float ratio = (x - bar.getPosition().x) / bar.getSize().x;
		float value = minValue + ratio * (maxValue - minValue);
		setValue(value);
		isDragging = true;
	}

	if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
		isDragging = false;
	}

	if (event.type == sf::Event::MouseMoved && isDragging) {
		float x = std::clamp(mousePos.x, bar.getPosition().x, bar.getPosition().x + bar.getSize().x);
		float ratio = (x - bar.getPosition().x) / bar.getSize().x;
		float value = minValue + ratio * (maxValue - minValue);
		setValue(value);
	}
}

void Slider::setValue(float value) {
	value = std::clamp(value, minValue, maxValue);
	currentValue = value;

	float ratio = (currentValue - minValue) / (maxValue - minValue);
	float x = bar.getPosition().x + ratio * bar.getSize().x;
	float y = bar.getPosition().y + bar.getSize().y / 2.f;
	handle.setPosition(x, y);

	if (onChange) {
		onChange(currentValue);
	}
}

float Slider::getValue() const {
	return currentValue;
}

void Slider::setCallback(std::function<void(float)> callback) {
	onChange = callback;
}

void Slider::setPosition(const sf::Vector2f& pos) {
	bar.setPosition(pos);
	setValue(currentValue);
}
void Slider::setSize(const sf::Vector2f& size) {
	bar.setSize(size);
	shape.setSize(sf::Vector2f(size.x + 20.f, 60.f));
	setValue(currentValue);
}

sf::Vector2f Slider::getPosition() const {
	return bar.getPosition();
}

sf::Vector2f Slider::getSize() const{
	return bar.getSize();
}

bool Slider::isBeingDragged() const{
	return isDragging;
}
