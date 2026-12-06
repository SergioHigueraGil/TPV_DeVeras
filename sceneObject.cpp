#include "sceneObject.h"

class PlayState;

bool SceneObject::Hit(const Rectangle& collision) {
	if (!posAndDim.hasIntersection(collision)) return false;
	return true;
}

PlayState* SceneObject::getState() const {
	return static_cast<PlayState*>(estado);
}
