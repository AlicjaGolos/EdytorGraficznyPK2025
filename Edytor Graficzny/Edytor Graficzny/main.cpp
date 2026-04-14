#include <SFML/Graphics.hpp>
#include "ObiektGraficzny.h"
#include "Brush.h"
#include "Circle.h"
#include "Rectangle.h"
#include "Square.h"
#include "Line.h"
#include "Triangle.h"
#include "RightTriangle.h"
#include "Ellipse.h"
#include "Button.h"
#include "Canvas.h"
#include "Ereaser.h"
#include "Slider.h"
#include "NumericInput.h"
#include "Colorpicker.h"

import FileManager;

enum class ToolType {
    Brush,
    Circle,
    Rectangle,
    Square,
    Line,
    Triangle,
    RightTriangle,
    Ellipse,
    Eraser
};

int main() {
    sf::RenderWindow window(sf::VideoMode({ 1800, 900 }), "Edytor Graficzny");
    window.setFramerateLimit(60);

    Canvas canvas;
    ToolType currentTool = ToolType::Brush;

    Brush brush(&canvas, sf::Color::Black, 5.f);
    Circle circle(&canvas, sf::Color::Black, 5.f, sf::Color::Transparent);
    Rectangle rectangle(&canvas, sf::Color::Black, 5.f, sf::Color::Transparent);
    Square square(&canvas, sf::Color::Black, 5.f, sf::Color::Transparent);
    Line line(&canvas, sf::Color::Black, 5.f);
    Triangle triangle(&canvas, sf::Color::Black, 5.f, sf::Color::Transparent);
    RightTriangle rightTriangle(&canvas, sf::Color::Black, 5.f, sf::Color::Transparent);
    Ellipse ellipse(&canvas, sf::Color::Black, 5.f, sf::Color::Transparent);
    Eraser eraser(canvas);

    ObiektGraficzny* activeTool = &brush;

    Slider thicknessSlider({ 1270.f, 10.f }, 1, 80, 5, "Thickness");
    NumericInput thicknessInput;
    ColorPicker colorPicker({ 1610.f, 10.f }, "Color");
    ColorPicker fillColorPicker({ 1610.f, 100.f }, "Fill Color");

    FileManager fileManager(canvas);

    thicknessInput.setPosition({ 1540.f, 18.f });
    thicknessInput.setValue(thicknessSlider.getValue());

    thicknessSlider.setCallback([&](float value) {
        if (activeTool) {
            activeTool->setThickness(value);
            thicknessInput.setValue(value);
        }
    });

    thicknessInput.setCallback([&](int value) {
        thicknessSlider.setValue(value);
        if (activeTool) activeTool->setThickness(value);
    });

    colorPicker.setCallback([&](sf::Color selectedColor) {
        if (activeTool) {
            activeTool->setColor(selectedColor);
        }
    });

    fillColorPicker.setCallback([&](sf::Color selectedColor) {
        if (activeTool) {
            activeTool->setFillColor(selectedColor);
        }

        });
 
    std::vector<std::unique_ptr<Button>> buttons;
    float y = 10.f;
    float x = 10.f;
    float w = 130.f;
    float h = 30.f;
    float s = 110.f;

    auto addButton = [&](const std::string& name, ToolType type, ObiektGraficzny* toolPtr) {
        buttons.push_back(std::make_unique<Button>(name, sf::Vector2f(x, y), sf::Vector2f(w, h)));
        buttons.back()->setCallback([&, toolPtr, type]() {
            if (activeTool) activeTool->reset(); 
            currentTool = type;
            activeTool = toolPtr;
            activeTool->setColor(colorPicker.getSelectedColor());
            activeTool->setFillColor(fillColorPicker.getSelectedColor());

            float t = thicknessSlider.getValue();
            activeTool->setThickness(t);
            });
        x += h + s;
        };

    auto isCursorOverUI = [&]() -> bool {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        for (const auto& b : buttons) {
            if (b->isButtonHovered()) return true;
        }

        if (thicknessSlider.isBeingDragged()) return true;

        if (thicknessInput.isInputActive()) return true;

        if (mouse.x >= 1610.f && mouse.x <= 1790.f &&
            ((mouse.y >= 10.f && mouse.y <= 90.f) || (mouse.y >= 100.f && mouse.y <= 180.f))) {
            return true;
        }

        return false;
       };

    addButton("Brush", ToolType::Brush, &brush);
    addButton("Circle", ToolType::Circle, &circle);
    addButton("Rectangle", ToolType::Rectangle, &rectangle);
    addButton("Square", ToolType::Square, &square);
    addButton("Line", ToolType::Line, &line);
    addButton("Triangle", ToolType::Triangle, &triangle);
    addButton("Right Triangle", ToolType::RightTriangle, &rightTriangle);
    addButton("Ellipse", ToolType::Ellipse, &ellipse);
    addButton("Eraser", ToolType::Eraser, &eraser);

    buttons.push_back(std::make_unique<Button>("Save Image", sf::Vector2f(x=10.f, y+h+10.f), sf::Vector2f(w, h)));
    buttons.back()->setCallback([&]() {
        fileManager.promptSaveAsDialog();
    });

    buttons.push_back(std::make_unique<Button>("Undo", sf::Vector2f(x+=h+s, y + h + 10.f), sf::Vector2f(w, h)));
    buttons.back()->setCallback([&]() {
        canvas.undo();
        });

    buttons.push_back(std::make_unique<Button>("Redo", sf::Vector2f(x += h + s, y + h + 10.f), sf::Vector2f(w, h)));
    buttons.back()->setCallback([&]() {
        canvas.redo();
        });

    buttons.push_back(std::make_unique<Button>("Clear", sf::Vector2f(x += h + s, y + h + 10.f), sf::Vector2f(w, h)));
    buttons.back()->setCallback([&]() {
        canvas.clear();
        });

    while (window.isOpen()){
        sf::Event e;
        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed) {
                if (fileManager.promptSaveOnExit()) {
                    window.close();
                }
            }

            for (auto& b : buttons) {
                b->handleEvent(e, window);
            }

            thicknessSlider.handleEvent(e, window);
            thicknessInput.handleEvent(e, window);
            colorPicker.handleEvent(e, window);
            fillColorPicker.handleEvent(e, window);
            canvas.handleEvent(e);


            if (activeTool && !isCursorOverUI()) {
                activeTool->handleEvent(window, e);
            }
  
        }

        window.clear(sf::Color::White);

        canvas.draw(window);

        if (activeTool) {
            activeTool->draw(window);
        }

        for (auto& b : buttons) {
            b->draw(window);
        }

        thicknessSlider.draw(window);
        thicknessInput.draw(window);
        colorPicker.draw(window);
        fillColorPicker.draw(window);


        window.display();
    }


    return 0;
}