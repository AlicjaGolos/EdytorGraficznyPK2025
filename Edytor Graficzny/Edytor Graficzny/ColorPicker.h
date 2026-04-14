#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <functional>

/**
 * @class ColorPicker
 * Komponent do wyboru koloru.
 * 
 * Umozliwia wybor koloru sposrod predefiniowanych opcji i wywolanie funckji zwrotnej po zmianie wyboru.
 */
class ColorPicker {
private:
    /**
     * Lista dostepnych kolorow do wyboru.
     */
    std::vector<sf::Color> colors;
    /**
     * Prostokaty reprezentujace wizualnie dostepne kolory.
     */
    std::vector<sf::RectangleShape> colorBoxes;

    /**
     * Indeks aktualnie wybranego koloru.
     */
    int selectedIndex = 0;

    /**
     * Pozycja komponentu ColorPicker.
     */
    sf::Vector2f position;
    /**
     * Czcionka do rysowania etykiety.
     */
    sf::Font font;
    /**
     * Etykieta ColorPicker.
     */
    sf::Text label;
    /**
     * Tlo komponentu.
     */
    sf::RectangleShape background;
    /**
     * Funkcja wywolywana po zmianie wybranego koloru.
     */
    std::function<void(sf::Color)> onChange;

public:
    /**
     * Konstruktor klasy ColorPicker.
     * 
     * @param pos - pozycja komponentu.
     * @param name - nazwa wyswietlana nad lista kolorow.
     */
    ColorPicker(const sf::Vector2f& pos, std::string name);
    /**
     * Rysuje komponent na podanym oknie renderujacym.
     * 
     * @param window - referencja do okna SFML.
     */
    void draw(sf::RenderWindow& window);
    /**
     * Obsluguje zdarzenia myszy.
     * 
     * @param event - zdarzenie systemowe.
     * @param window - referencja do okna SFML.
     */
    void handleEvent(const sf::Event& event, const sf::RenderWindow&window);
    /**
     * Zwraca aktualnie wybrany kolor.
     * 
     * @return Wybrany kolor typu sf::Color.
     */
    sf::Color getSelectedColor() const;
    /**
     * Ustawia funkcje wywolywana po zmianie koloru.
     * 
     * @param callback - funkcja typu void(sf:Color).
     */
    void setCallback(std::function<void(sf::Color)> callback);
};


