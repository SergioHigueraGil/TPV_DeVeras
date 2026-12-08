#include "gameState.h"
#include "gameObject.h"
#include "eventHandler.h"

void GameState::render() const {
	for (auto it = objetosCargados.begin(); it != objetosCargados.end(); ++it) {
		(*it)->render();
	}
}

bool GameState::update(float delta) {
	auto it = objetosCargados.begin();
	while (it != objetosCargados.end()) {
		if (!(*it)->update(delta)) {
			delete* it;
			it = objetosCargados.erase(it);
		}
		else {
			++it;
		}
	}
	return true;
}

void GameState::handleEvent(const SDL_Event& event) {
	for (auto it = eventHandlers.begin(); it != eventHandlers.end(); ++it) {
		(*it)->handleEvent(event);
	}
}

void GameState::addEventListener(EventHandler* handler) {
	eventHandlers.push_back(handler);
}

void GameState::addObject(GameObject* object) {
	objetosCargados.push_back(object);
}

Game* GameState::getGame() const {
	return juego;
}

GameState::~GameState() {
	for (GameObject* obj : objetosCargados) {
		delete obj;
	}
	objetosCargados.clear();
	eventHandlers.clear();
}
