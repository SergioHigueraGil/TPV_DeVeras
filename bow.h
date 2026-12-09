#pragma once

#include "rectangle.h"
#include "vector2D.h"
#include "sceneObject.h"
#include "texture.h"
#include "eventHandler.h"

class Game;
class PLayState;

class Bow : public SceneObject, public EventHandler{
private:
	Game* juego;
	Vector2D<> vel;
	int numflechas;
	bool armed;
public:
	Bow(Rectangle position, Vector2D<> velocity, int arrows, bool isArmed, Texture* bowTexture, Game* game, PlayState* state);
	~Bow();

	void handleEvent(const SDL_Event& event) override;
	void render() const override;
	bool update(float delta) override;

	// Método de guardado del objeto
	void save(std::ostream& out) const override;

	//Devuelve posicion del arco
	float getY() const;
	float getX() const;

	//Recive y gasta las flechas
	int getFlechas() const;
	void gastarFlecha();
	void setFlechas(int nuevasFlechas);

	//Identifica si el arco esta armado
	bool isArmed() const;
	bool isUnArmed();

	// Metodos setters para la carga de partida
	void setPosition(const Point2D<>& newPos);
	void setArmed(bool isArmed);
};
