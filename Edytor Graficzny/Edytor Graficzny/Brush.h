#pragma once
#include "ObiektGraficzny.h"
#include "Canvas.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <iostream>
#include <vector>

/**
* @class Brush
* narzedzie do rysowania swobodnych linii.
* 
* Tworzy plynne, laczone odcinki na podstawie ruchu myszy.
* Obsluguje grubosc i kolor pedzla.
*/
class Brush : public ObiektGraficzny{
private:
	/**
	 * Wektor przechowujacy narysowane slady pedzla.
	 */
	std::vector<sf::CircleShape> strokes;
	/**
	 * Poprzedni punkt, od ktorego rysowany jest kolejny odcinek.
	 */
	sf::Vector2f lastPoint;
	/**
	 * Wskaznik do canvasu do ktorego trafia obiekt po zakonczeniu rysowania.
	 */
	Canvas* canvas = nullptr;
	/**
	 * Zbrior aktualnie narysowanych linii.
	 */
	std::vector<sf::CircleShape> currentStroke;

public:
	/*
	* Konstruktor Brush.
	* 
	* @param can - canvas na ktorym rysowane sa obiekty.
	* @param c - Kolor linii.
	* @param t - Grubosc linii.
	*/
	Brush(Canvas* can, sf::Color c = sf::Color::Black, float t = 1.f);

	/**
	 * Obsluguje zdarzenia myszki.
	 *
	 * @param window - okno w ktorym odbywa sie rysowanie.
	 * @param event - zdarzenie systemowe.
	 */
	void handleEvent(sf::RenderWindow& window, sf::Event& event) override;

	/**
	 * Rysuje odcinki oraz podglad pedzla, jesli trwa rysowanie.
	 *
	 * @param window - Okno renderujace SFML.
	 */
	void draw(sf::RenderTarget& window) override;

	/**
	 * Sprawdza czy punkt znajduje sie na ktoryms z segmentow pedzla.
	 *
	 * @param point - punkt do sprawdzenia.
	 * @return - true jesli punkt nalezy do obiektu, false w przeciwnym razie.
	 */
	bool contains(const sf::Vector2f& point) const override;

	/**
	 * Resetuje stan pedzla.
	 * 
	 * Czysci wszystkie narysowane segmenty oraz aktualny slad pedzla.
	 */
	void reset() override;
};

