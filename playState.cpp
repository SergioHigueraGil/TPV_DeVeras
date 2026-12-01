#include "playState.h"

#include <fstream>

#include <stdexcept>

#include "fileFormatError.h"

#include "fileNotFound.h"

#include "sdlError.h"

#include "reward.h"

#include "game.h"

PlayState::PlayState(Game* game) {
	juego = game;
}

float PlayState::rando_rng(float menor, float mayor) {
	//Randzomiza el globo
	std::mt19937_64 gen(rd());
	std::uniform_real_distribution<float> dist(menor, mayor);
	rando = dist(gen);
	return rando;
}

void PlayState::sumarPuntosGlobo(int globosPrevios) { puntuacionActual += balpoints * (1 + globosPrevios); }
void PlayState::sumarFlechasCargadas() { numFlechasCargadas++; }
void PlayState::restarFlechasCargadas() { numFlechasCargadas--; }
void PlayState::restarGlobosCargados() { numGlobosCargados--; }
void PlayState::restarPuntosMariposa(int puntos) { { puntuacionActual -= puntos; } if (puntuacionActual < 0) { puntuacionActual = 0; } }
int PlayState::getPuntuacion() const { return puntuacionActual; }

int PlayState::getFlechas() const {
	if (bow != nullptr) {
		return bow->getFlechas();
	}
	return 0;
}

//Metodo par cargar atributos del archivo
bool PlayState::loadLevel(const string& n) {
	ifstream archivo(string(LEVEL_ROOT) + n);
	if (!archivo.is_open()) throw new FileNotFound(n);

	int línea = 0;
	try {

		while (objetosCargados.size() > 1) {
			delete objetosCargados.back();
			objetosCargados.pop_back();
		}
		numGlobosCargados = 0;
		numFlechasCargadas = 0;
		puntuacionActual = 0;

		string etiqueta;
		int r, g, b;


		while (archivo >> etiqueta) {
			línea++;
			if (etiqueta == "bgcolor")  archivo >> r >> g >> b;
			else if (etiqueta == "arrows")  archivo >> flechasIniciales;
			else if (etiqueta == "baldelay")  archivo >> balDelay;
			else if (etiqueta == "balpoints")  archivo >> balpoints;
			else if (etiqueta == "goal")  archivo >> goal;
			else if (etiqueta == "butterflies")  archivo >> numMariposasIniciales;
		}

		colorFondoJuego.r = r;
		colorFondoJuego.g = g;
		colorFondoJuego.b = b;
		colorFondoJuego.a = 255;

		archivo.close();

		for (int i = 0; i < numMariposasIniciales; ++i) {
			Rectangle rect(Point2D<>(rando_rng(200.f, WINDOW_WIDTH - TAM_FRAME_MARIPOSA_X),
				rando_rng(60.f, WINDOW_HEIGHT - TAM_FRAME_MARIPOSA_Y)),
				TAM_FRAME_MARIPOSA_X, TAM_FRAME_MARIPOSA_Y);
			Vector2D<> vel(rando_rng(-2.f, 2.f), rando_rng(-2.f, 2.f));
			int color = static_cast<int>(rando_rng(0, 3));

			objetosCargados.push_back(new Butterfly(rect, vel, color, juego->getTexture(), juego));
		}

		if (bow != nullptr) {
			bow->setFlechas(flechasIniciales);
		}
	}
	catch (...) {
		throw new FileFormatError(n, línea);
	}


	return true;
}
