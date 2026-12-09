#pragma once
#include <vector>
#include "mobileObject.h"

class Game;

class PlayState;

//Tamaño de frame de globo
static constexpr int TAM_FRAME_GLOBO_X = 148/3;
static constexpr int TAM_FRAME_GLOBO_Y = 164/3;
// Número de globos a generar 
static constexpr int NUM_GLOBOS_A_GENERAR = 10;
// Numero de colores de los globos
static constexpr int NUM_COLORES_GLOBOS = 7;



class Balloon : public MobileObject{
private:
	//Atributos de balloon
	Game* juego;
	int color;
	bool wasHit;
	int frame;
	float frameTime;
	int globosPreviosCombo = 0;
public:
	Balloon(Rectangle position, Vector2D<> velocity, int ballonColor, Texture* ballonTexture, Game* game, PlayState* state);
	~Balloon();
	bool Hit(const Rectangle&) override;
	void render() const override;
	bool update(float delta) override;

	// Método de guardado del objeto
	void save(std::ostream& out) const override;

	// Devuelve la información del globo
	float getY() const;
	float getX() const;
	float getVelY() const;
	int getColor() const;

	void setCombo(int combo) { globosPreviosCombo = combo; }
};
