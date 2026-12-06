#include "gameState.h"
#include "gameObject.h"
#include "eventHandler.h"

void GameState::render() const {
	for (auto it = objetosCargados.begin(); it != objetosCargados.end(); ++it) {
		(*it)->render();
	}
}

bool GameState::update(float delta) {
	for (auto it = objetosCargados.begin(); it != objetosCargados.end(); ++it) {
		(*it)->update(delta);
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

Game* GameState::getGame() const {
	return juego;
}
