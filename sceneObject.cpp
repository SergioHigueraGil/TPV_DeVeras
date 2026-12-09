#include "sceneObject.h"
#include "playState.h"

bool SceneObject::Hit(const Rectangle& collision) {
	if (!posAndDim.hasIntersection(collision)) return false;
	return true;
}

PlayState* SceneObject::getState() const {
	return static_cast<PlayState*>(estado);
}

void SceneObject::setListIterator(std::list<SceneObject*>::iterator i) {
	it = i;
}

void SceneObject::save(std::ostream& out) const {
	// Se mantiene vacía para que sus hijos la hereden y guarde cada uno lo que necesite
}
