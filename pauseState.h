#pragma once
#include "gameState.h"
#include "fileDialog.h"

class PlayState;

class PauseState : public GameState {
private:
	PlayState* playState;
	FileDialog* fileDialog;

	static constexpr float BTN_WIDTH = 240.0f;
	static constexpr float BTN_HEIGHT = 40.0f;
	static constexpr float CENTER_X = 280.0f;
	static constexpr float START_Y = 235.0f;
	static constexpr float SPACING_Y = 55.0f;
public:
	PauseState(Game* game, PlayState* activePlayState);
	virtual ~PauseState() = default;

	bool update(float delta) override;
	void render() const override; // Ver con el profe
	void handleEvent(const SDL_Event& event) override; // Esto tambn

	//void eventListener(const SDL_Event&) override;
	//void addObject() override;

};
