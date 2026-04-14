#pragma once
#include <SFML/Graphics.hpp>
#include "ObiektGraficzny.h"
#include "Canvas.h"

/**
 * @class Eraser
 * Narzedzie do usuwania obiektow z canvas.
 */
class Eraser : public ObiektGraficzny {
    /**
     * Wskaznik do plotna z ktorego usuwane beda obiekty.
     */
    Canvas& canvas;
    /**
     * Rozmiar gumki.
     */
    float size;
    /**
     * Ksztalt do podgladu gumki.
     */
    sf::CircleShape previewShape;

public:
    /**
     * Konstruktor gumki.
     * 
     * @param c - wskaznik do aktualnego canvasu
     * @param s - rozmiar gumki (domyslnie 2)
     */
    Eraser(Canvas& c, float s = 2.f);

    /**
     * Przechwytuje zdarzenia i sprawdza klikniecie do usuniecia obiektow.
     *
     * @param window - okno sfml na ktorym dziala gumka
     * @param event - zdarzenie sfml
     */
    void handleEvent(sf::RenderWindow& window, sf::Event& event) override;

    /**
     * Rysuje podglad dzialania gumki
     *
     * @param window - okno sfml
     */
    void draw(sf::RenderWindow& window) override;

    /**
     * Rysuje podglad dzialania gumki
     *
     * @param target - obiekt renderujacy sfml
     */
    void draw(sf::RenderTarget& target) override;

    /**
    * Zmienia rozmiar gumki.
    */
    void setSize(float s);

    /**
     * Sprawdza czy punkt nalezy (zawsze zwraca false, potrzebna implementacja poniewaz dziedziczy po ObiektGraficzny.
     * 
     * @param point - punkt do sprawdzenia
	 * @return - zawsze false
     */
    bool contains(const sf::Vector2f& point) const override;

    /**
     * Resetuje stan gumki.
     */
    void reset() override;
};
