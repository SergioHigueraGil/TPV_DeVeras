#pragma once
#include <list>
#include <SDL3/SDL.h>

class Game;
class GameObject;
class EventHandler;

using namespace std; 

class GameState {
protected:
	list<GameObject*> objetosJuego; // A veces da error de no encontrar GameObject no se porqué
	list<EventHandler*> manejadoresEventos;
	Game* juego;
public:
	virtual bool update(int delta);
	virtual void render() const;
	virtual void handleEvent(SDL_Event&);
	virtual void eventListener(const SDL_Event&);
	virtual void addObject();
	Game* getGame() const;
};
