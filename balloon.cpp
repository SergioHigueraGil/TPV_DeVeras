#include "rectangle.h"
#include "vector2D.h"
#include "texture.h"
#include "balloon.h"
#include "game.h"
#include "reward.h"
#include "playState.h"

using namespace std;

namespace {
	constexpr float EXPLOSION_FRAME_DELAY = 0.2f;
	constexpr int BALLOON_FRAME_COUNT = 6;

	constexpr float REWARD_DROP_CHANCE = 0.3f;
	constexpr float REWARD_TYPE_CHANCE = 1.0f/3.0f;
	constexpr float REWARD_WIDTH = 48.0f;
	constexpr float REWARD_HEIGHT = 24.0f;}

Balloon::Balloon(Rectangle position, Vector2D<> velocity, int balloonColor, Texture* balloonTexture, Game* game, PlayState* state)
{
	posAndDim = position;
	vel = velocity;
	color = balloonColor;
	textura = balloonTexture;
	juego = game;
	estado = state;
	wasHit = false;
	frame = 0; 
	frameTime = 0.0f;
}

Balloon::~Balloon() {

}

// Si hay intersección, inicia la animación de explosión una sola vez.
bool Balloon::Hit(const Rectangle& collision)
{
	if (wasHit || !posAndDim.hasIntersection(collision)) {
		return false;
	}

	wasHit = true;
	frame = 0;
	frameTime = 0.0f;

	// Probabilidad del 30% de soltar recompensa
	if (getState()->rando_rng(0.0f, 1.0f) < REWARD_DROP_CHANCE) {
		Reward::Type tipo;
		float r = getState()->rando_rng(0.0f, 1.0f);

		if (r < REWARD_TYPE_CHANCE) {
			tipo = Reward::SLOW_DOWN;
		}
		else if (r < REWARD_TYPE_CHANCE * 2.0f) {
			tipo = Reward::EXTRA_ARROWS;
		}
		else {
			tipo = Reward::LEVEL_UP;
		}

		// Creamos la recompensa en la posición actual del globo
		Rectangle rewardPos(posAndDim.getTopLeftCorner(), REWARD_WIDTH, REWARD_HEIGHT);
		getState()->pushObject(new Reward(rewardPos, tipo, juego->getTexture(Game::TextureName::REWARDS), getState()));
	}


	return true;
}

bool Balloon::update(float delta)
{
	// Una vez alcanzado, el globo deja de moverse y reproduce la explosión.
	if (wasHit && SDL_GetTicks() >= frameTime) {
		frameTime = SDL_GetTicks() + EXPLOSION_FRAME_DELAY;
		++frame;
		if (frame >= BALLOON_FRAME_COUNT) {
			getState()->sumarPuntosGlobo(globosPreviosCombo);
			getState()->restarGlobosCargados();
			return false;
		}
		return true; 
	}

	MobileObject::update(delta);

	SDL_FRect posActual = posAndDim.to_sdl();
	if (posActual.y + posActual.h <= 0) {
		getState()->restarGlobosCargados();
		return false;
	}
	return true;
}

void Balloon::render()const
{
	if (textura != nullptr)
	{
		SDL_FRect pos = posAndDim.to_sdl();
		(*textura).renderFrame(pos, color, frame);
	}
}

float Balloon::getY() const { return posAndDim.to_sdl().y; }
float Balloon::getX() const { return posAndDim.to_sdl().x; }
float Balloon::getVelY() const { return vel.getY(); }
int Balloon::getColor() const { return color; }

void Balloon::save(std::ostream& out) const {
	out << "Balloon " << getX() << " " << getY() << " " << getVelY() << " " << getColor() << '\n';
}



