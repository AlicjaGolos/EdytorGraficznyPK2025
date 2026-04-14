#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <iostream>

/**
* @class ObiektGraficzny
* Klasa bazowa reprezentujaca dowolny obiekt graficzny.
* 
* Udostepnia wspolne wlasciwosci dla wszystkich rysowalnych narzedzi.
* Obsluguje grubosc, kolor obrysu, kolor wypelnienia oraz poczatek rysowania.
*/
class ObiektGraficzny {
protected:
	/**
	 * Grubosc (obrysu) obiektu.
	 */
	float thickness=1.f;
	/**
	 * Kolor (obrysu) obiektu.
	 */
	sf::Color color=sf::Color::Black;
	/**
	 * Kolor wypelnienia obiektu (jesli dotyczy).
	 * Domyslnie przezroczysty.
	 */
	sf::Color fillColor = sf::Color::Transparent;
	/**
	 * Flaga informujaca, czy obiekt jest rysowany (czy mysz jest wcisnieta).
	 */
	bool isDrawing = false;
	/**
	 * Punkt poczatkowy rysowania.
	 */
	sf::Vector2f startPoint;

public:
	/**
	* Metoda czysto wirtualna obslugujaca zdarzenia myszki
	* 
	* @param window - Referencja do okna SFML w ktorym odbywa sie rysowanie.
	* @param event - Biezace zdarzenie systemowe.
	*/
	virtual void handleEvent(sf::RenderWindow& window, sf::Event& event) = 0;

	/**
	 * Wirtualna metoda rysujaca obiekt na oknie.
	 *
	 * @param window - Okno renderujace SFML
	 */
	virtual void draw(sf::RenderTarget& target) = 0;

	virtual void draw(sf::RenderWindow& window) {
		draw(static_cast<sf::RenderTarget&>(window));
	}

	/**
	* Ustawia kolor (obrysu) obiektu.
	*
	* @param c - kolor obiektu.
	*/
	virtual void setColor(const sf::Color& c) { color = c; }

	/**
	* Ustawia grubosc (obrysu) obiektu.
	* 
	* @param t - grubosc w pikselach.
	*/
	virtual void setThickness(const float& t) { thickness = t; }

	/**
	 * Ustawia kolor wypelnienia (jesli dotyczy).
	 * 
	 * @param i - Kolor wypelnienia .
	 */
	virtual void setFillColor(const sf::Color& i) { fillColor = i; }

	/**
	 * Sprawdza czy punkt znajduje sie wewnatrz obiektu.
	 * 
	 * @param point - pozycja kursora
	 * @return true jesli punkt nalezy, false w przeciwnym wypadku
	 */
	virtual bool contains(const sf::Vector2f& point) const = 0;

	/**
	 * Wirtualny destruktor
	 * 
	 * Zwalnia zasoby zwiazane z obiektem.
	 */
	virtual ~ObiektGraficzny() = default;
	

	virtual void reset() { isDrawing = false; }
};

