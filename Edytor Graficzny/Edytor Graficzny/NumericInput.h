#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <functional>
/**
 * @class NumericInput
 * Prosty komponent do wprowadzania wartosci liczbowych.
 * 
 * Umozliwia uzytkownikowi edycje liczby calkowitej przez klawiature/
 * Komponent obsluguje zdarzenia klawiatury, rysuje sie jako pole tekstowe
 * i moze wywolywac funkcje zwrotna po zmianie wartosci
 */
class NumericInput{
	/**
	 * Prostakat reprezentujacy pole wejsciowe.
	 */
	sf::RectangleShape box;
	/**
	 * Tekst aktualnie wpisywany przez uzytkownika.
	 */
	sf::Text text;
	/**
	 * Aktualna zawartosc pola w formie tekstowej.
	 */
	sf::Font font;

	/**
	* Aktualna zawartosc pola w formie tekstowej.
	 */
	std::string currentText = "0";
	/**
	* Ostatnia poprawnie zparsowana liczba.
	 */
	std::string lastValidText = "0";
	/**
	 * Flaga informujaca czy pole wejsciowe jest aktywne.
	 */
	bool isActive = false;

	/**
	 * Funkcja wywolywana po zmianie wartosci.
	 */
	std::function<void(int)> onChange;
	/**
	 * Timer do oblugi migajacego kursora.
	 */
	sf::Clock cursorTimer;
	/**
	 * Flaga informujaca czy aktualnie wyswietlac kursor.
	 */
	bool showCursor = true;
	/**
	 * Aktualizuje wyswietlany tekst.
	 * 
	 * @param forceShow - wymusza odswiezenie tekstu niezaleznie od stanu kursora.
	 */
	void updateText(bool forceShow = false);

public:
	/**
	 * Konstruktor domyslny NumericInput.
	 * 
	 */
	NumericInput();
	/**
	 * Ustawia rozmiar pola tekstowego.
	 * 
	 * @param pos - pozycja lewego gornego rogu.
	 */
	void setPosition(const sf::Vector2f& pos);
	/**
	 * Ustawia rozmiar pola tekstowego.
	 * 
	 * @param size - wektor szerokosci i wysokosci.
	 */
	void setSize(const sf::Vector2f& size);
	/**
	 * Ustawia aktualna wartosc liczbowa.
	 * 
	 * @param value - nowa wartosc.
	 */
	void setValue(int value);
	/**
	 * Pobiera aktualna wartosc liczbowa.
	 * 
	 * @return wartosc jako int.
	 */
	int getValue() const;
	/**
	 * Rysuje komponent na podanym oknie.
	 * 
	 * @param window - okno renderujace SFML.
	 */
	void draw(sf::RenderWindow& window);
	/**
	 * Obsluguje zdarzenia klawiatury i myszy.
	 * 
	 * @param event - zdarzenie systemowe.
	 * @param window - okno renderujace SFML.
	 */
	void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
	/**
	 * Ustawia funkcje zwrotna wywolywana po zmianie wartosci.
	 * 
	 * @param callback - funkcja przyjmujaca int.
	 */
	void setCallback(std::function<void(int)> callback);
	/**
	 * Zwraca informacje, czy pole wejsciowe jest aktywne.
	 * 
	 * @return true jesli aktywne, false w przeciwnym razie. 
	 */
	bool isInputActive() const;
};

