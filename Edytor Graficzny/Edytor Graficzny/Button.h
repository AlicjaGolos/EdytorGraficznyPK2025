#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <string>
/**
 * @class Button
 * Prosty przycisk oparty o SFML.
 */
class Button{
private:
	/**
	 * Ksztalt prostokata reprezentujacego tlo przycisku.
	 */
	sf::RectangleShape shape;
	/**
	 * Tekst wysweitlany na przycisku.
	 */
	sf::Text label;
	/**
	 * Czcionka tekstu wyswietlanego na przycisku.
	 */
	sf::Font font;
	/**
	 * Funkcja wywolywana przy wcisnieciu przycisku.
	 */
	std::function<void()> onClick;
	/**
	 * Flaga informujaca czy przycisk jest wcisniety.
	 */
	bool isPressed = false;
	/**
	 * Flaga informujaca czy kursor jest nad przyciskiem.
	 */
	bool isHovered = false;

public:
	/**
	 * Konstruktor Button
	 * 
	 * @param text - tekst na przycisku.
	 * @param position - pozycja przycisku.
	 * @param size - rozmiar przycisku.
	 */
	Button(const std::string& text, const sf::Vector2f& position, const sf::Vector2f& size);

	/**
	 * Ustawia funkcje wywolywana po kliknieciu przycisku.
	 * 
	 * @param callback - funkcja wywolana po kliknieciu
	 */
	void setCallback(std::function<void()> callback);

	/**
	 * Obslujuje klikniecie mysza.
	 * 
	 * @param event - zdarzenie systemowe
	 * @param window - okno w ktorym sprawdzane jest klikniecie
	 */
	void handleEvent(const sf::Event& event, const sf::RenderWindow& window);

	/**
	 * Rysuje przycisk na ekranie.
	 * 
	 * @param window - okno w ktorym rysowany jest przycisk
	 */
	void draw(sf::RenderWindow& window);

	/**
	 * 
	 * @return zwraca wartosc flagi isHovered
	 */
	bool isButtonHovered();
};




