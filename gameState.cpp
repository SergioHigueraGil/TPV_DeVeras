#include "gameState.h"
#include "gameObject.h"

void GameState::render() const {
	for (auto it = objetosJuego.begin(); it != objetosJuego.end(); ++it) {
		(*it)->render();
	}
}

bool GameState::update(int delta) {
	for (auto it = objetosJuego.begin(); it != objetosJuego.end(); ++it) {
		(*it)->update(delta);
	}
	return true;
}

void GameState::handleEvent(SDL_Event& event) {
	for (auto it = manejadoresEventos.begin(); it != manejadoresEventos.end(); ++it) {
		// TODO: Meter aqui lo del handleEvent
	}
}

Game* GameState::getGame() const {
	return juego;
}
