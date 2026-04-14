#pragma once
#include <SFML/Graphics.hpp>
#include <functional>

/**
 * @class Slider.
 * 
 * Klasa reprezentujaca prosty suwak do wyboru wartosci liczbowej.
 * 
 * Suwak sklada sie z paska, uchwytu i etykiety. 
 * Pozwala uzytkownikowi przeciagac uchwyt, aby wybrac wartosc z okreslonego zakresu.
 */
class Slider {
private:
    /**
     * Pasek reprezentujacy tlo suwaka.
     */
    sf::RectangleShape bar;
    /**
     * Uchwyt suwaka.
     */
    sf::CircleShape handle;
    /**
     * Minimalna wartosc suwaka.
     */
    float minValue;
    /**
     * Maksymalna wartosc suwaka.
     */
    float maxValue;
    /**
     * Aktualna wartosc suwaka.
     */
    float currentValue;
    /**
     * Funkcja wywolywana przy zmianie wartosci.
     */
    std::function<void(float)> onChange;
    /**
     * Flaga informujaca czy uchwyt jest przeciagany.
     */
    bool isDragging = false;
    /**
     * Ksztalt prostokata reprezentujacego tlo suwaka.
     */
    sf::RectangleShape shape;
    /**
     * Tekst wysweitlany nad suwakiem.
     */
    sf::Text label;
    /**
     * Czcionka tekstu wyswietlanego nad suwakiem.
     */
    sf::Font font;

public:
    /**
     * Konstruktor klasy Slider.
     * 
     * @param position - pozycja suwaka na ekranie.
     * @param min - minimalna wartosc.
     * @param max - maksymalna wartosc.
     * @param initial - wartosc poczatkowa.
     * @param text - etykieta wyswietlana nad suwakiem.
     */
    Slider(const sf::Vector2f& position, float min, float max, float initial, const std::string& text);
    /**
     * Rysuje suwak na podanym oknie.
     * 
     * @param window - referencja do okna SFML.
     */
    void draw(sf::RenderWindow& window);
    /**
     * Obsluguje zdarzenia myszy.
     * 
     * @param event - zdarzenie systemowe.
     * @param window - referencja do okna.
     */
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    /**
     * Ustawia aktualna wartosc suwaka.
     * 
     * @param value - nowa wartosc.
     */
    void setValue(float value);
    /**
     * Zwraca aktualna wartosc suwaka.
     * 
     * @return - wartosc z przedzialu {min,max}.
     */
    float getValue() const;
    /**
     * Ustawia funkcje wywolywana przy zmianie wartosci.
     * 
     * @param callback - funkcja lambda lub std::function.
     */
    void setCallback(std::function<void(float)> callback);
    /**
     * Ustawia pozycje suwaka.
     * 
     * @param pos - nowa pozycja.
     */
    void setPosition(const sf::Vector2f& pos);
    /**
     * Ustawia rozmiar paska suwaka.
     * 
     * @param size - nowy rozmiar.
     */
    void setSize(const sf::Vector2f& size);
    /**
     * Zwraca pozycje suwaka.
     * 
     * @return pozycja (lewy gorny rog). 
     */
    sf::Vector2f getPosition() const;
    /**
     * Zwraca rozmiar suwaka.
     * 
     * @return rozmiar paska
     */
    sf::Vector2f getSize() const;
    /**
     * Zwraca true, jesli uchwyt suwaka jest przeciagany.
     * 
     * @return ture jesli trwa przeciaganie
     */
    bool isBeingDragged() const;

};

