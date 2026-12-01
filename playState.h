#pragma once
#include "gameState.h"
#include "sceneObject.h"
#include "bow.h"
#include "infobar.h"

// TOADD: lista de objetos de escena y colision
class PlayState : public GameState {
private:
	list<SceneObject*> objetosCargados;
	Bow* bow;
	InfoBar* infoBar;
public:
	// PLayState(Game* game);

	bool update(int delta) override;
	void render() const override; // Ver con el profe
	void handleEvent(SDL_Event& event) override; // Esto tambn
	
	void eventListener(const SDL_Event&) override;
	void addObject() override;

};
