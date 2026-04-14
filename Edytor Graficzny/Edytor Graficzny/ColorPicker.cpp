#include "ColorPicker.h"

ColorPicker::ColorPicker(const sf::Vector2f& pos, std::string name) : position(pos){
	font.loadFromFile("ARIAL.TTF");

	label.setFont(font);
	label.setCharacterSize(16);
	label.setFillColor(sf::Color::Black);
	label.setString(name);
	label.setPosition(position.x + 10, position.y + 5);

	background.setSize({ 180.f, 90.f });
	background.setFillColor(sf::Color(220, 220, 220));
	background.setOutlineColor(sf::Color::Black);
	background.setOutlineThickness(1.f);
	background.setPosition(position);

	colors = {
		sf::Color::Black,
		sf::Color::White,
		sf::Color::Blue,
		sf::Color::Cyan,
		sf::Color::Green,
		sf::Color::Magenta,
		sf::Color(128, 0, 128),
		sf::Color::Red,
		sf::Color::Yellow,
		sf::Color::Transparent
	};

	for (int i = 0; i < colors.size(); i++) {
		sf::RectangleShape box;
		box.setSize({ 20.f, 20.f });
		float spacing = 10.f;
		float boxSize = 20.f;
		int cols = 5;

		int row = i / cols;
		int col = i % cols;

		float x = position.x + 10.f + col * (boxSize + spacing);
		float y = position.y + 30.f + row * (boxSize + spacing);
		box.setPosition(x, y);

		if (colors[i] == sf::Color::Transparent) {
			box.setFillColor(sf::Color::White);
		}
		else {
			box.setFillColor(colors[i]);
		}

		box.setOutlineThickness(1.5);
		box.setOutlineColor(i == selectedIndex ? sf::Color::Black : sf::Color::Transparent);
		colorBoxes.push_back(box);

	}
}

void ColorPicker::draw(sf::RenderWindow& window) {
	window.draw(background);
	window.draw(label);
	for (int i = 0; i < colorBoxes.size();i++) {
		const auto& box = colorBoxes[i];
		window.draw(box);

		if (colors[i] == sf::Color::Transparent) {
			sf::Vector2f size = box.getSize();
			float crossLength = std::sqrt(size.x * size.x + size.y * size.y) * 0.7;

			sf::RectangleShape cross1, cross2;
			cross1.setSize({ crossLength,2.f});
			cross2.setSize({ crossLength,2.f });
			cross1.setFillColor(sf::Color::Red);
			cross2.setFillColor(sf::Color::Red);
			cross1.setOrigin(crossLength/2.f, 1.f);
			cross2.setOrigin(crossLength/2.f, 1.f);

			cross1.setRotation(45.f);
			cross2.setRotation(-45.f);

			sf::Vector2f center = box.getPosition() + box.getSize() / 2.f;
			cross1.setPosition(center);
			cross2.setPosition(center);

			window.draw(cross1);
			window.draw(cross2);


		}
	}
}
void ColorPicker::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
	if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
		sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));

		for (int i = 0; i < colorBoxes.size(); i++) {
			if (colorBoxes[i].getGlobalBounds().contains(mouse)) {
				selectedIndex = i;

				for (int j = 0; j < colorBoxes.size();j++) {
					colorBoxes[j].setOutlineColor(j == i ? sf::Color::Black : sf::Color::Transparent);
				}

				if (onChange) {
					onChange(colors[i]);
				}
				break;
			}
		}
	}
}

sf::Color ColorPicker::getSelectedColor() const {
	return colors[selectedIndex];
}

void ColorPicker::setCallback(std::function<void(sf::Color)> callback){
	onChange = callback;
}
