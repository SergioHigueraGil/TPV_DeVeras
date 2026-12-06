#include "game.h"
#include <string>
#include <SDL3_image/SDL_image.h>
#include "texture.h"
#include "bow.h"
#include <list>
#include <random>
#include "infobar.h"
#include "sdlError.h"
#include "playState.h"


using namespace std;


// Estructura para especificar las texturas que hay que
// cargar y el tamaño de su matriz de frames
struct TextureSpec
{
	const char* name;
	int nrows = 1;
	int ncols = 1;
};

constexpr array<TextureSpec, Game::NUM_TEXTURES> textureList{
	TextureSpec {"background1.png", 1, 1}, {"bow.png", 1, 2},
	{"arrow.png"}, {"balloons.png", 7, 6}, {"digits.png", 1, 10}, {"butterfly.png", 4, 10},
	{ "rewards.png", 10, 8 }
};

Game* Game::getGame() {
	return this;
}


SDL_Window* Game::getWindow(){
	return window;
}
	

SDL_Renderer* Game::getRenderer() const { return renderer; }

inline Texture*
Game::getTexture(TextureName name) const
{
	return textures[name];
}



Game::Game()
{
	// Carga SDL y crea la ventana con su renderizador
	if (!SDL_Init(SDL_INIT_VIDEO))
		throw "SDL_Init: "s + SDL_GetError();

	if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE,
		WINDOW_WIDTH, WINDOW_HEIGHT,
		0, &window, &renderer))
		throw "window or renderer: "s + SDL_GetError();

	// Carga las texturas al inicio
	try {
		textures.fill(nullptr);
		string imgRoot = IMAGE_ROOT;

		for (size_t i = 0; i < textures.size(); i++) {
			auto [name, nrows, ncols] = textureList[i];
			textures[i] = new Texture(renderer, (imgRoot + name).c_str(), nrows, ncols);
		}

		//Elige el archivo a cargar
		
	}

	catch (...) {
		// TODO: liberar la memoria reservada
		throw new SDLError();// relanza la excepción
	}
}

Game::~Game()
{
	for (auto text : textures) {
		delete text;
	}
	
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	// TODO: liberar la memoria reservada por la clase
}


void
Game::run()
{
	pushState(new PlayState(this));

	exit = false;

	endGame = false;

	while (!endGame && !empty()) {

		// 1. Recoger eventos de SDL.
		SDL_Event event;

		while (SDL_PollEvent(&event)) {

			if (event.type == SDL_EVENT_QUIT) {
				exit = true;
			}
			else {
				handleEvent(event);
			}
		}
	}

	SDL_Delay(16);
	update(0.016f);
	render(); 
}


