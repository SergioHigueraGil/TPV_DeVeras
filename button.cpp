#include "button.h"

Button::Button(const Rectangle& rect, Texture* tex, GameState* state)
    : Label(rect, tex, state), isHovered(false)
{
}

void Button::connect(Callback cb)
{
    callbacks.push_back(cb);
}

void Button::handleEvent(const SDL_Event& event)
{
    if (event.type == SDL_EVENT_MOUSE_MOTION) {
        Point2D<> mousePos(event.motion.x, event.motion.y);
        isHovered = getRect().isInside(mousePos);
    }
    else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event.button.button == SDL_BUTTON_LEFT) {
            Point2D<> clickPos(event.button.x, event.button.y);
            if (getRect().isInside(clickPos)) {
                for (const auto& cb : callbacks) {
                    cb();
                }
            }
        }
    }
}

void Button::render() const
{
    Texture* tex = getTexture();
    if (tex != nullptr) {
        if (isHovered) {
            tex->render(getRect().to_sdl(), HOVER_COLOR);
        }
        else {
            Label::render();
        }
    }
}
