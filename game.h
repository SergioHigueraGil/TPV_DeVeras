#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <array>
#include <list>
#include <istream>
#include <vector>
#include <random>
#include "gameObject.h"
#include "sceneObject.h"
#include "mobileObject.h"
#include "bow.h"
#include "arrow.h"
#include "balloon.h"
#include "rectangle.h"
#include "infobar.h"
#include "butterfly.h"
#include "gameError.h"
#include "gameStateMachine.h"


// Declaraciones anticipadas
class Texture;

/**
 * Clase principal del juego.
 */
class Game
{
public:
	// Número de actualizaciones por segundo
	static constexpr int FRAME_RATE = 30;
	// Periodo entre actualizaciones en milisegundos
	static constexpr int FRAME_PERIOD = 1000 / FRAME_RATE;
	// Tamaño real de la ventana
	static constexpr int WINDOW_WIDTH = 800;
	static constexpr int WINDOW_HEIGHT = 600;

	static constexpr float SLOW_DOWN_DURATION = 10.0f;
	static constexpr float SLOW_DOWN_FACTOR = 0.5f;

	enum TextureName
	{
		BACKGROUND = 0,
		BOW, 
		ARROW,
		BALLOON,
		DIGITS,
		BUTTERFLY,
		REWARDS,
		NUM_TEXTURES
		
	};

private:
	//Array de guardado de texturas
	std::array<Texture*, NUM_TEXTURES> textures;

	// Dimensiones de la ventana
	SDL_Window* window;
	SDL_Renderer* renderer;


public:

	Game();
	~Game();

	Game* getGame();

	SDL_Window* getWindow();

	//using GameStateMachine::pushState;

	// Obtiene una textura por su nombre
	Texture* getTexture(TextureName name) const;

	SDL_Renderer* getRenderer() const;

	// Ejecuta el bucle principal del juego
	void run();

	

};



#endif // GAME_H
