#pragma once
#include <list>
#include <SDL3/SDL.h>

class Game;
class GameObject;
class EventHandler;

using namespace std; 

class GameState {
protected:
	list<GameObject*> objetosCargados;
	list<EventHandler*> eventHandlers;
	Game* juego;
public:
	virtual bool update(float delta);
	virtual void render() const;
	virtual void handleEvent(const SDL_Event&);
	// virtual void eventListener(const SDL_Event&);
	virtual void addEventListener(EventHandler* handler);
	virtual void addObject(GameObject*);
	Game* getGame() const;
	virtual ~GameState();
};
