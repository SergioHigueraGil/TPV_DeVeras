#pragma once
#include "mobileObject.h"

class PlayState;

constexpr float BOW_OFFSET_X = 20.f;
constexpr float BOW_OFFSET_Y = 24.f;

class Arrow : public MobileObject {
private:
	int globosExplotados = 0;
public:
	//Crea Arrow
	Arrow(Rectangle position, Vector2D<> velocity, Texture* arrowTexture, PlayState* state);
	~Arrow();

	void render() const override;
	bool update(float dt) override;

	void Disparar(float arcoX, float arcoY);

	// Método de guardado del objeto
	void save(std::ostream& out) const override;

	Rectangle getBounds();

	// Devuelve la posición de la flecha
	float getY() const;
	float getX() const;

	float getVelX() const;
};
