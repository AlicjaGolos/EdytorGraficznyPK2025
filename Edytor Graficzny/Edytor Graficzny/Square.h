#pragma once
#include "Rectangle.h"
#include <SFML/Graphics.hpp>
/**
 * @class Square
 * Narzedzie do rysowania kwadratow (dziedziczy po rectangle).
 * 
 * Kwadrat jest tworzony jako szczegolny przypadek prostokata 
 */
class Square : public Rectangle{
public:
	/**
	 * Konstruktor klasy Square.
	 *
	 * @param can - canvas na ktorym rysowane sa obiekty
	 * @param c - Kolor obrysu.
	 * @param t - Grubosc obrysu.
	 * @param i - Kolor wypelnienia.
	 */
	Square(Canvas* can, sf::Color c = sf::Color::Black, float t = 2.f, sf::Color i = sf::Color::Transparent);
	/**
	 * Obsluguje zdarzenia myszki 
	 *
	 * @param window - okno w ktorym odbywa sie rysowanie.
	 * @param event - zdarzenie systemowe.
	 */
	void handleEvent(sf::RenderWindow& window, sf::Event& event);

	/**
	 * Rysuje podglad Kwadratu, jesli trwa rysowanie.
	 *
	 * @param window - Okno renderujace SFML
	 */
	void draw(sf::RenderTarget& window) override;
	/**
	 * Resetuje stan narzedzia.
	 *
	 */
	void reset() override;

};

