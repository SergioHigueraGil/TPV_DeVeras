#pragma once
#include "gameState.h"
#include "fileDialog.h"

class MainMenuState : public GameState {
private:
    FileDialog* fileDialog;

    static constexpr float BTN_WIDTH = 240.0f;
    static constexpr float BTN_HEIGHT = 45.0f;
    static constexpr float CENTER_X = 280.0f;
    static constexpr float START_Y = 265.0f;
    static constexpr float SPACING_Y = 65.0f;

public:
    MainMenuState(Game* game);
    virtual ~MainMenuState() = default;
};
