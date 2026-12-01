#include "mobileObject.h"

namespace {
	constexpr float BASE_FPS = 60.0f;
}

bool MobileObject::update(float delta) {
	float factor = delta * BASE_FPS;
	posAndDim.move(Vector2D<>(vel.getX() * factor, vel.getY() * factor));
	return true;
}
