#pragma once
#include "rectangle.h"
#include "gameObject.h"
#include "texture.h"
#include "list"

class PlayState;

class SceneObject : public GameObject{
protected:
	Rectangle posAndDim;
	Texture* textura;
	std::list<SceneObject*>::iterator it;
public:
	virtual bool Hit(const Rectangle&);
	PlayState* getState() const;
	virtual void save(std::ostream& out) const;
	void setListIterator(std::list<SceneObject*>::iterator i);
};
