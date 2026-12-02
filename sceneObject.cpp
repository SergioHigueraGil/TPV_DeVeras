#include "sceneObject.h"

bool SceneObject::Hit(const Rectangle& collision) {
	if (!posAndDim.hasIntersection(collision)) return false;
	return true;
}

PlayState* SceneObject::getState() const {
	return dynamic_cast<PlayState*>(estado);
}
