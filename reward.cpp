#include "reward.h"
#include "game.h"
#include "gameState.h"
#include "playState.h"

Reward::Reward(Rectangle position, Type rewardType, Texture* rewardTexture, GameState* game)
{
    posAndDim = position;
    textura = rewardTexture;
    estado = game;
    type = rewardType;
    frame = 0;
    frameTime = 0.0f;
    immuneTimer = IMMUNE_DURATION;
    alive = true;
}


bool Reward::Hit(const Rectangle& collision)
{
    if (!alive || immuneTimer > 0.0f || !posAndDim.hasIntersection(collision)) {
        return false;
    }

    alive = false;

    if (type == LEVEL_UP) {
        getState()->levelUp();
    }
    else if (type == EXTRA_ARROWS) {
        getState()->addExtraArrows(EXTRA_ARROWS_AMOUNT);
    }
    else if (type == SLOW_DOWN) {
        getState()->slowDown();
    }

    return true;
}

bool Reward::update(float delta)
{
    if (!alive) {
        return false;
    }

    if (immuneTimer > 0.0f) {
        immuneTimer -= delta;
    }

    // Descenso vertical
    posAndDim.move(Vector2D<>(0.0f, FALL_SPEED * delta));

    // Se destruye al salir por abajo de la ventana
    SDL_FRect posActual = posAndDim.to_sdl();
    if (posActual.y >= Game::WINDOW_HEIGHT) {
        alive = false;
        return false;
    }

    // Animación de rotación usando float y delta
    frameTime += delta;
    if (frameTime >= ANIM_FRAME_DELAY) {
        frameTime = 0.0f;
        frame = (frame + 1) % REWARD_FRAME_COUNT;
    }

    return true;
}

void Reward::render() const
{
    if (textura != nullptr) {
        SDL_FRect pos = posAndDim.to_sdl();
        int row = static_cast<int>(type);
        (*textura).renderFrame(pos, row, frame);
    }
}

float Reward::getY() const { return posAndDim.to_sdl().y; }
float Reward::getX() const { return posAndDim.to_sdl().x; }
Reward::Type Reward::getType() const { return type; }

void Reward::save(std::ostream& out) const {
    out << "Reward " << getX() << " " << getY() << " " << getType() << '\n';
}
