#pragma once
#include "ObiektGraficzny.h"
#include "Canvas.h"

/**
 * @class Rectangle
 * Narzedzie do rysowania prostokatow.
 *
 * Pozwala narysowac prostokat przeciagajac myszka.
 * Obsluguje kolor, grubosc i wypelnienie.
 */
class Rectangle : public ObiektGraficzny{
protected:
	/**
	 * Wektor przechowujacy narysowane prostokaty.
	 */
	std::vector<sf::RectangleShape> rectangles;
	/**
	* Podglad rysowanego prostokata przed zatwierdzeniem.
	*/
	sf::RectangleShape previewRect;
	/**
	 * Wskaznik do canvasu do ktorego trafia obiekt po zakonczeniu rysowania.
	 */
	Canvas* canvas = nullptr;

public:
	/**
	 * Konstruktor klasy Rectangle.
	 *
	 * @param can - canvas na ktorym rysowane sa obiekty
	 * @param c - Kolor obrysu.
	 * @param t - Grubosc obrysu.
	 * @param i - Kolor wypelnienia.
	 */
	Rectangle(Canvas* can, sf::Color c = sf::Color::Black, float t = 2.f, sf::Color i = sf::Color::Transparent);
	/**
	 * Obsluguje zdarzenia myszki 
	 *
	 * Rysuje na klikniecia, przeciagniecia i puszczenia myszki.
	 * Generuje podglad i dodaje obiekt po zakonczeniu rysowania.
	 *
	 * @param window - okno w ktorym odbywa sie rysowanie.
	 * @param event - zdarzenie systemowe.
	 */
	void handleEvent(sf::RenderWindow& window, sf::Event& event) override;

	/**
	 * Rysuje podglad prostakata, jesli trwa rysowanie.
	 *
	 * @param window - Okno renderujace SFML
	 */
	void draw(sf::RenderTarget& window) override;

	/**
	 * Sprawdza czy punkt znajduje sie wewnatrz prostokata (zaleznie od wypelnienia)
	 *
	 * @param point - punkt do sprawdzenia
	 * @return - true jesli punkt nalezy do obiektu, false w przeciwnym razie
	 */
	bool contains(const sf::Vector2f& point) const override;
	/**
	 * Resetuje stan narzedzia.
	 *
	 */
	void reset() override;

};

