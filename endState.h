#pragma once
#include "gameState.h"

class EndState : public GameState {
private:
    int finalLevel;
    int finalScore;

    static constexpr float LBL_WIDTH = 180.0f;
    static constexpr float LBL_HEIGHT = 45.0f;
    static constexpr float DIGIT_SIZE = 32.0f;
    static constexpr float BTN_WIDTH = 240.0f;
    static constexpr float BTN_HEIGHT = 45.0f;

    void renderNumber(int number, float startX, float y) const;
public:
    EndState(Game* game, int levelReached, int scoreObtained);
    virtual ~EndState() = default;

	bool update(float delta) override;
	void render() const override; // Ver con el profe
	void handleEvent(const SDL_Event& event) override; // Esto tambn

	//void eventListener(const SDL_Event&) override;
	//void addObject() override;

};
