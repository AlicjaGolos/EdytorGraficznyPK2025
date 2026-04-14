#pragma once
#include "ObiektGraficzny.h"
#include "Canvas.h"

/**
 * @class Triangle
 * Narzedzie do rysowania trojkatow rownoramiennych. 
 * 
 * Pozwala narysowac trojkat przeciagajac myszka od podstawy do konca.
 * Trojkat jest budowany na tej podstawie.
 * Obsluguje kolor, grubosc i wypelnienie.
 */
class Triangle : public ObiektGraficzny{
private:
	/**
	 * Wektor przechowujacy narysowane trojkaty.
	 */
	std::vector<sf::ConvexShape> triangles;
	/**
	 * Podglad rysowanego trojkata przed zatwierdzeniem.
	 */
	sf::ConvexShape previewTriangle;
	/**
	 * Wskaznik do canvasu do ktorego trafia obiekt po zakonczeniu rysowania.
	 */
	Canvas* canvas = nullptr;

public:
	/**
	 * Konstruktor klasy Triangle.
	 *
	 * @param can - canvas na ktorym rysowane sa obiekty
	 * @param c - Kolor obrysu.
	 * @param t - Grubosc obrysu.
	 * @param i - Kolor wypelnienia.
	 */
	Triangle(Canvas* can, sf::Color c = sf::Color::Black, float t = 2.f, sf::Color i = sf::Color::Transparent);
	/**
	 * Obsluguje zdarzenia myszki 
	 * 
	 * @param window - okno w ktorym odbywa sie rysowanie.
	 * @param event - zdarzenie systemowe.
	 */
	void handleEvent(sf::RenderWindow& window, sf::Event& event) override;
	/**
	 * Rysuje podglad trojkata, jesli trwa rysowanie.
	 *
	 * @param window - Okno renderujace SFML
	 */
	void draw(sf::RenderTarget& window) override;
	/**
	 * Sprawdza czy punkt znajduje sie znajduje sie wewnatrz trojkata (zaleznie od wypelnienia)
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

