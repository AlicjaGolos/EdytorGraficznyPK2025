#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "ObiektGraficzny.h"
#include <stack>

/**
 * @class Canvas
 * Klasa reprezentujaca glowne plotno rysunkowe.
 * 
 * Przechowuje wszystkie narysowane obiekty graficzne i umozliwia ich rysowanie (poprawne wyswietlanie)
 * usuwanie oraz czyszczenie. Dziala jako centralny kontener zarzadzajacy rysunkami
 */

class Canvas {
    /**
     * Lista obiektow graficznych dodanych do plotna.
     */
    std::vector<std::shared_ptr<ObiektGraficzny>> objects;
    /**
     * Stos przechowujacy historie stanu obiektow do operacji cofania.
     */
    std::stack<std::vector<std::shared_ptr<ObiektGraficzny>>> undoStack;
    /**
     * Stos przechowujacy historie stanu obiektow do operacji ponawiania.
     */
    std::stack<std::vector<std::shared_ptr<ObiektGraficzny>>> redoStack;
    /**
     * Rozmiar obszaru roboczego.
     */
    sf::Vector2u size = { 1800, 900 };

public:
    /**
     * Konstruktor klasy Canvas.
     */
    Canvas();

    /**
     * Rysuje wszystkie obiekty na podanym oknie SFML.
     * 
     * @param window - referencja do okna renderujacego
     */
    void draw(sf::RenderTarget& target);

    /**
     * Dodaje nowy obiekt graficzny do plotna.
     * 
     * @param obj - wkaznik do obiektu graficznego (shared_ptr)
     */
    void addObject(std::shared_ptr<ObiektGraficzny> obj);

    /**
     * Usuwa podany obiekt z plotna (jesli istnieje).
     * 
     * @param obj - wskaznik do obiektu do usuniecia (shared_ptr)
     */
    void removeObject(const std::shared_ptr<ObiektGraficzny>& obj);

    /**
     * Czysci wszystkie obiekty z plotna.
     * 
     */
    void clear();

    /**
     * Zwraca stala referencje do listy wszystkich obiektow.
     * 
     * @return Stala referencja do wektora wskaznikow obiektow
     */
    const std::vector<std::shared_ptr<ObiektGraficzny>>& getObjects() const;

    /**
     * Przywraca poprzedni stan plotna (cofa ostatnia akcje).
     * 
     */
    void undo();

    /**
     * Przywraca cofnieta akcje.
     * 
     */
    void redo();

    /**
     * Zapisuje aktualny stan plotna (dla undo/redo).
     * 
     */
    void saveState();

    /**
     * Obsluguje zdarzenia systemowe (klawisze skrotow dla undo/redo.
     * 
     * @param event - zdarzenie systemowe
     */
    void handleEvent(const sf::Event& event);
    /**
     * Zwraca rozmiar canvasu.
     * 
     * @return wektor dwuwymiarowy reprezentujacy szerokosc i wysokosc
     */
    sf::Vector2u getSize() const;
};
