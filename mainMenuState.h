#pragma once
#include "gameState.h"

class PauseState : public GameState {
private:

public:
	bool update(float delta) override;
	void render() const override; // Ver con el profe
	void handleEvent(const SDL_Event& event) override; // Esto tambn

	//void eventListener(const SDL_Event&) override;
	//void addObject() override;

};
