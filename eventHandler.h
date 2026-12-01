#pragma once
#include <SDL3/SDL.h>

class EventHandler {
public:
    virtual void handleEvent(const SDL_Event& event) = 0;
    virtual ~EventHandler() = default;
};
