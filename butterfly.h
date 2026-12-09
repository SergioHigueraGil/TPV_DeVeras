#pragma once
#include <vector>
#include "mobileObject.h"

//Tamaño de frame de butterfly
constexpr int TAM_FRAME_MARIPOSA_X = 32; 
constexpr int TAM_FRAME_MARIPOSA_Y = 32;

constexpr int PENALIZACION_MARIPOSA = 10;

class Butterfly : public MobileObject {
private:
	//Atributos de butterfly
	int color;
	bool wasHit;
	int frame;
	float frameTime;
	float animTimer;    // Temporizador en segundos para animación
	float dirTimer;     // Temporizador en segundos para dirección
<<<<<<< Updated upstream

	
=======
>>>>>>> Stashed changes

public:
	Butterfly(Rectangle position, Vector2D<> velocity, int butterflyColor, Texture* butterflyTexture, GameState* state);
	~Butterfly();
	bool Hit(const Rectangle&) override;
	void render() const override;
	bool update(float delta) override;

	// Método de guardado del objeto
	void save(std::ostream& out) const override;

	//Devuelve posicion del insecto
	float getY() const;
	float getX() const;

	float getVelX() const;
	float getVelY() const;
};
#pragma once
