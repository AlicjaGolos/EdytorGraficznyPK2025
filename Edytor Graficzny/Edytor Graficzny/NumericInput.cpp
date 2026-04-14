#include "NumericInput.h"

NumericInput::NumericInput(){
	font.loadFromFile("ARIAL.TTF");

	box.setSize(sf::Vector2f(60.f, 30.f));
	box.setFillColor(sf::Color(255, 255, 255));
	box.setOutlineThickness(1.f);
	box.setOutlineColor(sf::Color::Black);

	text.setFont(font);
	text.setCharacterSize(18);
	text.setFillColor(sf::Color::Black);
	updateText();
}

void NumericInput::setPosition(const sf::Vector2f& pos){
	box.setPosition(pos);
	text.setPosition(pos.x + 5.f, pos.y + 5.f);
}

void NumericInput::setSize(const sf::Vector2f& size) {
	box.setSize(size);
}

void NumericInput::updateText(bool forceShow) {
	std::string display = currentText;
	if (isActive && (showCursor || forceShow)) {
		display += '|';
	}
	text.setString(display);
}


void NumericInput::draw(sf::RenderWindow& window) {
	window.draw(box);
	window.draw(text);

	if (isActive && cursorTimer.getElapsedTime().asSeconds() > 0.5) {
		showCursor = !showCursor;
		cursorTimer.restart();
		updateText();
	}
}

void NumericInput::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
	if (event.type == sf::Event::MouseButtonPressed) {
		sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
		isActive = box.getGlobalBounds().contains(mouse);
		box.setOutlineColor(isActive ? sf::Color::Blue : sf::Color::Black);
		text.setFillColor(isActive ? sf::Color::Blue : sf::Color::Black);
	}

	if (!isActive) return;

	if (event.type == sf::Event::TextEntered) {
		char entered = event.text.unicode;

		if (std::isdigit(entered)) {
			currentText += entered;
		}
		else if (entered == '\b' && !currentText.empty()) {
			currentText.pop_back();
		}

		updateText();
	}

	if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
		try {
			int val = std::stoi(currentText);
			if (val >= 1 && val <= 80) {
				lastValidText = currentText;
				if (onChange) onChange(val);
			}
			else {
				currentText = lastValidText;
			}
		}
		catch (...) {
			currentText = lastValidText;
		}

		isActive = false;
		box.setOutlineColor(sf::Color::Black);
		text.setFillColor(sf::Color::Black);
		updateText();
	}
}

void NumericInput::setValue(int value) {
	value = std::clamp(value, 0, 80);
	currentText = std::to_string(value);
	lastValidText = currentText;
	updateText();
}

int NumericInput::getValue() const {
	try {
		return std::stoi(currentText);
	}
	catch (...) {
		return std::stoi(lastValidText);
	}
}

void NumericInput::setCallback(std::function<void(int)> callback) {
	onChange = callback;
}

bool NumericInput::isInputActive() const{
	return isActive;
}
