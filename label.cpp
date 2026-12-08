#include "label.h"

Label::Label(const Rectangle& rect, Texture* tex, GameState* state)
    : posAndDim(rect), texture(tex)
{
    estado = state;
}

void Label::render() const
{
    if (texture != nullptr) {
        texture->render(posAndDim.to_sdl());
    }
}

bool Label::update(float dt)
{
    return true; 
}
