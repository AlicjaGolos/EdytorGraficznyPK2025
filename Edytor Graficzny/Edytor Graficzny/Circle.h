#pragma once
#include "ObiektGraficzny.h"
#include "Canvas.h"
#include <SFML/Graphics.hpp>

/**
* @class Circle
* Narzedzie do rysowania obiektow.
* 
* Pozwala narysowac okrag przeciagajac myszke od srodka.
* Obsluguje kolor, grubosc i wypelnienie.
*/
class Circle : public ObiektGraficzny {
private:
	/**
	 * Wektor przechowujacy narysowane okregi.
	 */
	std::vector<sf::CircleShape> circles;
	/**
	 * Podglad rysowanego okregu przed zatwierdzeniem.
	 */
	sf::CircleShape previewCircle;
	/**
	 * Wskaznik do canvasu do ktorego trafia obiekt po zakonczeniu rysowania.
	 */
	Canvas* canvas = nullptr;

public:
	/**
	 * Konstruktor klasy circle.
	 * 
	 * @param can - canvas na ktorym rysowane sa obiekty
	 * @param c - Kolor obrysu. 
	 * @param t - Grubosc obrysu.  
	 * @param i - Kolor wypelnienia.
	 */
	Circle(Canvas* can, sf::Color c = sf::Color::Black, float t = 2.f, sf::Color f = sf::Color::Transparent);

	/**
	 * Obsluguje zdarzenia myszki 
	 * 
	 * @param window - okno w ktorym odbywa sie rysowanie.
	 * @param event - zdarzenie systemowe.
	 */
	void handleEvent(sf::RenderWindow& window, sf::Event& event) override;

	/**
	 * Rysuje podglad okregu, jesli trwa rysowanie.
	 *
	 * @param window - Okno renderujace SFML
	 */
	void draw(sf::RenderTarget& target) override;

	/**
	 * Sprawdza czy punkt znajduje sie wewnatrz Okregu (zaleznie od wypelnienia)
	 * 
	 * @param point - punkt do sprawdzenia
	 * @return - true jesli punkt nalezy do obiektu, false w przeciwnym razie
	 */
	bool contains(const sf::Vector2f& point) const override;

	/**
	 * Resetuje stan narzedzia do rysowania okregow.
	 *
	 * Czysci wszystkie narysowane okregi oraz aktualny slad okregu.
	 */
	void reset() override;
};
