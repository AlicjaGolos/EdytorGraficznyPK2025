#pragma once
#include "ObiektGraficzny.h"
#include "Canvas.h"

/**
 * @class Line
 * Narzedzie do rysowania prostych linii.
 *
 * Pozwala narysowac linie pod punktu poczatkowego do koncowego.
 * Obsluguje kolor, grubosc i wypelnienie.
 */
class Line : public ObiektGraficzny{
private:
	/**
	 * Wektor przechowujacy narysowane linie.
	 */
	std::vector<sf::RectangleShape> lines;
	/**
	* Podglad rysowanej linii przed zatwierdzeniem.
	*/
	sf::RectangleShape previewLine;
	/**
	 * Wskaznik do canvasu do ktorego trafia obiekt po zakonczeniu rysowania.
	 */
	Canvas* canvas = nullptr;

public:
	/**
	 * Konstruktor klasy Line.
	 *
	 * @param can - canvas na ktorym rysowane sa obiekty
	 * @param c - Kolor obrysu.
	 * @param t - Grubosc obrysu.
	 */
	Line(Canvas* can, sf::Color c = sf::Color::Black, float t = 2.f);
	/**
	 * Obsluguje zdarzenia myszki
	 * 
	 * @param window - okno w ktorym odbywa sie rysowanie.
	 * @param event - zdarzenie systemowe.
	 */
	void handleEvent(sf::RenderWindow& window, sf::Event& event) override;
	/**
	 * Rysuje podglad linii, jesli trwa rysowanie.
	 *
	 * @param window - Okno renderujace SFML
	 */
	void draw(sf::RenderTarget& window) override;

	/**
	 * Sprawdza czy punkt znajduje sie na linii
	 *
	 * @param point - punkt do sprawdzenia
	 * @return - true jesli punkt nalezy do obiektu, false w przeciwnym razie
	 */
	bool contains(const sf::Vector2f& point) const override;

	/**
	 * Resetuje stan narzedzia do rysowania linii.
	 *
	 * Czysci wszystkie narysowane linie oraz aktualny podglad.
	 */
	void reset() override;

};

