#pragma once
#include <list>
#include "game.h"
#include "eventHandler.h"

using namespace std; 

class GameState {
protected:
	list<GameObject*> objetosJuego;
	list<EventHandler*> manejadoresEventos;
	Game* juego;
public:
	bool update();
	void render() const;
	void handleEvent();
	void eventListener(const SDL_Event&);
	void addObject();
	Game* getGame() const;
};
