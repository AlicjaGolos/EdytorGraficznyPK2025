#include "Button.h"

Button::Button(const std::string& text, const sf::Vector2f& position, const sf::Vector2f& size) {
	shape.setPosition(position);
	shape.setSize(size);
	shape.setFillColor(sf::Color(220, 220, 220));
	shape.setOutlineThickness(1.f);
	shape.setOutlineColor(sf::Color::Black);
	
	font.loadFromFile("ARIAL.TTF");
	label.setFont(font);
	label.setString(text);
	label.setCharacterSize(16);
	label.setFillColor(sf::Color::Black);
    sf::FloatRect textBounds = label.getLocalBounds();
    label.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height / 2.f);
    label.setPosition(position.x + size.x / 2.f, position.y + size.y / 2.f);
}

void Button::setCallback(std::function<void()> callback){
	onClick = callback;
}

void Button::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    bool containsMouse = shape.getGlobalBounds().contains(mouse);

    if (containsMouse && !isPressed) {
        isHovered = true;
        shape.setFillColor(sf::Color(240, 240, 240));  
    }
    else if (!isPressed) {
        isHovered = false;
        shape.setFillColor(sf::Color(220, 220, 220)); 
    }

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        if (containsMouse) {
            isPressed = true;
            shape.setFillColor(sf::Color(180, 180, 180)); 
        }
    }
    else if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
        if (isPressed && containsMouse) {
            if (onClick) onClick();
        }
        isPressed = false;
        shape.setFillColor(isHovered ? sf::Color(240, 240, 240) : sf::Color(220, 220, 220));
    }
}


void Button::draw(sf::RenderWindow& window) {
	window.draw(shape);
	window.draw(label);
}

bool Button::isButtonHovered(){
    return isHovered;
}
