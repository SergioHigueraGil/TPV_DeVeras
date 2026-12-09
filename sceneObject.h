#pragma once
#include "rectangle.h"
#include "gameObject.h"
#include "texture.h"

class PlayState;

class SceneObject : public GameObject{
protected:
	Rectangle posAndDim;
	Texture* textura;
public:
	virtual bool Hit(const Rectangle&);
	PlayState* getState() const;
	virtual void save(std::ostream& out) const;
};

// Sobrecarga de operador de salida para la escritura de la savefile con cada objeto
inline std::ostream& operator<<(std::ostream& out, const SceneObject& obj) {
	obj.save(out);
	return out;
}
