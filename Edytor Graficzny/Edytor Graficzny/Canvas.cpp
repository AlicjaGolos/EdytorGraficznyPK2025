#include "Canvas.h"

Canvas::Canvas() {}

void Canvas::draw(sf::RenderTarget& target){
	for (const auto& obj : objects) {
		obj->draw(target);
	}
}

void Canvas::addObject(std::shared_ptr<ObiektGraficzny> obj){
	saveState();
	objects.push_back(obj);
}

void Canvas::removeObject(const std::shared_ptr<ObiektGraficzny>& obj){
	auto it = std::find(objects.begin(), objects.end(), obj);
	if (it != objects.end()) {
		saveState();
		objects.erase(it);
	}
}

void Canvas::clear(){
	if(!objects.empty()){
		saveState();
		objects.clear();
	}
}

const std::vector<std::shared_ptr<ObiektGraficzny>>& Canvas::getObjects() const {
	return objects;
}

void Canvas::undo() {
	if (!undoStack.empty()) {
		redoStack.push(objects);
		objects = undoStack.top();
		undoStack.pop();
	}
}

void Canvas::redo() {
	if (!redoStack.empty()) {
		undoStack.push(objects);
		objects = redoStack.top();
		redoStack.pop();
	}
}
void Canvas::saveState(){
	undoStack.push(objects);
	while (!redoStack.empty()) {
		redoStack.pop();
	}
}

void Canvas::handleEvent(const sf::Event& event) {
	if (event.type == sf::Event::KeyPressed && sf::Keyboard::isKeyPressed(sf::Keyboard::LControl)) {
		if (event.key.code == sf::Keyboard::Z) {
			undo();
		}
		else if (event.key.code == sf::Keyboard::Y) {
			redo();
		}
	}
}

sf::Vector2u Canvas::getSize() const {
	return size;
}
