#pragma once
#include "ObiektGraficzny.h"
#include "Canvas.h"

/**
 * @class Ellipse
 * Narzedzie do rysowania elipsy.
 *
 * Pozwala narysowac elipse jako sf::ConvexShape przez przeciagniecie mysza.
 * Obsluguje kolor, grubosc i wypelnienie.
 */
class Ellipse : public ObiektGraficzny{
private:
	/**
	 * Wektor przechowujacy narysowane elipsy.
	 */
	std::vector<sf::ConvexShape> ellipses;
	/**
	* Podglad rysowanej elipsy przed zatwierdzeniem.
	*/
	sf::ConvexShape previewEllipse;
	/**
	* Liczba punktow przyblizajacych ksztalt elipsy.
	*/
	const int pointCount = 100;
	/**
	 * Wskaznik do canvasu do ktorego trafia obiekt po zakonczeniu rysowania.
	 */
	Canvas* canvas = nullptr;

public:
	/**
	 * Konstruktor klasy Ellipse.
	 *
	 * @param can - canvas na ktorym rysowane sa obiekty
	 * @param c - Kolor obrysu.
	 * @param t - Grubosc obrysu.
	 * @param i - Kolor wypelnienia.
	 */
	Ellipse(Canvas* can, sf::Color c = sf::Color::Black, float t = 2.f, sf::Color i = sf::Color::Transparent);
	/**
	 * Obsluguje zdarzenia myszki
	 * @param window - okno w ktorym odbywa sie rysowanie.
	 * @param event - zdarzenie systemowe.
	 */
	void handleEvent(sf::RenderWindow& window, sf::Event& event) override;
	/**
	 * Rysuje podglad elipsy, jesli trwa rysowanie.
	 *
	 * @param window - Okno renderujace SFML
	 */
	void draw(sf::RenderTarget& window) override;

	/**
	 * Sprawdza czy punkt znajduje sie znajduje sie wewnatrz elipsy (zaleznie od wypelnienia)
	 *
	 * @param point - punkt do sprawdzenia
	 * @return - true jesli punkt nalezy do obiektu, false w przeciwnym razie
	 */
	bool contains(const sf::Vector2f& point) const override;

	/**
	 * Resetuje stan narzedzia do rysowania elipsy.
	 *
	 * Czysci wszystkie narysowane segmenty oraz aktualny slad elipsy.
	 */
	void reset() override;

};

