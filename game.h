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
class Game : private GameStateMachine {
public:
	// Constantes
	constexpr static const char* WINDOW_TITLE = "Bow & Arrow 1.0";
	constexpr static const char* IMAGE_ROOT = "../assets/images/";
	constexpr static const char* LEVEL_ROOT = "../assets/levels/";
	constexpr static const char* SAVEFILE_ROOT = "../assets/";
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
		MENU_BACKGROUND,
		BTN_CARGAR,
		BTN_CONTINUAR,
		BTN_GUARDAR,
		BTN_NUEVA_PARTIDA,
		BTN_SALIR,
		BTN_VOLVER_MENU,
		LBL_NIVEL,
		LBL_PUNTUACION,
		NUM_TEXTURES
		
	};

private:
	//Array de guardado de texturas
	std::array<Texture*, NUM_TEXTURES> textures;

	// Variable de salida de programa
	bool exit;

	// Variable de fin de juego
	bool endGame;

	// Dimensiones de la ventana
	SDL_Window* window;
	SDL_Renderer* renderer;


public:

	Game();
	~Game();

	Game* getGame();

	SDL_Window* getWindow();

	using GameStateMachine::pushState;
	using GameStateMachine::popState;
	using GameStateMachine::replaceState;

	// Obtiene una textura por su nombre
	Texture* getTexture(TextureName name) const;

	SDL_Renderer* getRenderer() const;

	// Ejecuta el bucle principal del juego
	void run();

	void gameEnded();

};



#endif // GAME_H
