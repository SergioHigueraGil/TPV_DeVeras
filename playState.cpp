#include "playState.h"
#include <fstream>
#include <stdexcept>
#include "fileFormatError.h"
#include "fileNotFound.h"
#include "sdlError.h"
#include "reward.h"
#include "balloon.h"
#include "infobar.h"
#include "bow.h"
#include "butterfly.h"
#include "game.h"
#include "eventHandler.h"

class SceneObject;

PlayState::PlayState(Game* game){
	
	juego = game;

	//Crea el arco
	Point2D<> posArco(100.f, 300.f);
	Rectangle Arco(posArco, 64.f, 64.f);
	Vector2D<> velArco(0.f, 0.f);

	bow = new Bow(Arco, velArco, flechasIniciales, true, juego->getTexture(Game::TextureName::BOW), juego, this);

	objetosCargados.push_back(bow);

	//Crea la infobar
	infoBar = new InfoBar(0.f, 0.f, (float)Game::WINDOW_WIDTH, 50.f, juego->getTexture(Game::TextureName::DIGITS), juego, this);

	objetosCargados.push_back(infoBar);

	loadLevel(to_string(nivelActual) + ".txt");
}

PlayState::~PlayState() {
	//Eliminamos todo lo que sobre
	delete infoBar;

	for (auto* object : objetosCargados) {
		delete object;
	}
	objetosCargados.clear();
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
	ifstream archivo(string(Game::LEVEL_ROOT) + n);
	if (!archivo.is_open()) throw new FileNotFound(n);

	int línea = 0;
	try {

		while (objetosCargados.size() > 2) {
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
			Rectangle rect(Point2D<>(rando_rng(200.f, Game::WINDOW_WIDTH - TAM_FRAME_MARIPOSA_X),
				rando_rng(60.f, Game::WINDOW_HEIGHT - TAM_FRAME_MARIPOSA_Y)),
				TAM_FRAME_MARIPOSA_X, TAM_FRAME_MARIPOSA_Y);
			Vector2D<> vel(rando_rng(-2.f, 2.f), rando_rng(-2.f, 2.f));
			int color = static_cast<int>(rando_rng(0, 3));

			objetosCargados.push_back(new Butterfly(rect, vel, color, juego->getTexture(Game::TextureName::BUTTERFLY), this));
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

void PlayState::loadSaveFile(const string& n) {
	ifstream archivo(string(Game::SAVEFILE_ROOT) + n);

	if (!archivo.is_open()) throw std::runtime_error("No se pudo abrir el archivo de nivel: " + n);

	int newFlechas;

	string etiqueta;

	int linea = 0;
	try {
		while (archivo >> etiqueta) {
			linea++;
			if (etiqueta == "Puntuacion") archivo >> puntuacionActual;
			if (etiqueta == "Meta") archivo >> goal;
			if (etiqueta == "FlechasRestantes") {
				archivo >> newFlechas;
				bow->setFlechas(newFlechas);
			}
		}
	}
	catch (...) {
		throw new FileFormatError(n, linea);
	}
}

void PlayState::saveGame() {
	ofstream archivo(string(Game::SAVEFILE_ROOT) + "savefile.txt");
	archivo << "Puntacion" << puntuacionActual << endl;
	archivo << "Meta" << goal << endl;
	archivo << "FlechasRestantes" << bow->getFlechas() << endl;
}

void PlayState::render() const {

	//Renderiza el fondo
	SDL_SetRenderDrawColor(juego->getRenderer(), colorFondoJuego.r, colorFondoJuego.g, colorFondoJuego.b, colorFondoJuego.a);

	SDL_RenderClear(juego->getRenderer());

	// Renderiza todos los objetos cargados
	GameState::render();

	SDL_RenderPresent(juego->getRenderer());

}

bool PlayState::update(float delta) {

	GameState::update(delta);

	if (slowDownTimer > 0.0f) {
		slowDownTimer -= delta;
		delta *= Game::SLOW_DOWN_FACTOR;
	}

	//Bucle de generación de globos
	if (numGlobosCargados < NUM_GLOBOS_A_GENERAR && SDL_GetTicks() - time > balDelay) {
		// Generación de posición de inicio (horizontal) y velocidad del globo
		rando_rng(Game::WINDOW_WIDTH / 3, Game::WINDOW_WIDTH - TAM_FRAME_GLOBO_X);
		Point2D<> posGlobo(rando, Game::WINDOW_HEIGHT);
		Rectangle Globo(posGlobo, TAM_FRAME_GLOBO_X, TAM_FRAME_GLOBO_Y);
		rando_rng(-4.f, -1.f);
		Vector2D<> velGlobo(0.f, rando);

		// Generación de color aleatorio
		rando_rng(0, 6);
		SceneObject* globo = new Balloon(Globo, velGlobo, rando, juego->getTexture(Game::TextureName::BALLOON), juego, this);

		// Inserción del globo en la lista deobjetos cargados de game
		objetosCargados.push_back(globo);
		numGlobosCargados++;



		// Reinicio del tiempo de delay
		time = SDL_GetTicks();

	}

	//  El juego sigue en caso de conseguir el goal
	if (goal > 0 && puntuacionActual >= goal || pendingLevelUp) {
		pendingLevelUp = false;
		nivelActual++;
		if (!loadLevel(to_string(nivelActual) + ".txt")) {
			
		}
	}
	// El arco no tiene flechas y no quedan flechas en el aire
	else if (bow->getFlechas() == 0 && numFlechasCargadas <= 0) {
		
	}
	
	if (exit) return false;
	return true;
}

void PlayState::handleEvent(const SDL_Event& event) {
	GameState::handleEvent(event);

	if (bow != nullptr) {
		bow->handleEvent(event);
	}

	// Eventos de carga y guardado de partida
	if (event.key.key == SDLK_O &&
		(event.key.mod & SDL_KMOD_CTRL)) {
		loadSaveFile("savefile.txt");
	}

	if (event.key.key == SDLK_S &&
		(event.key.mod & SDL_KMOD_CTRL)) {
		saveGame();
	}
}

void PlayState::pushArrow(Arrow* flecha) {
	objetosCargados.push_back(flecha);
}

bool PlayState::checkCollision(const Rectangle& rect)
{
	//Comprueba la colisión
	for (GameObject* object : objetosCargados) {
		Balloon* globo = dynamic_cast<Balloon*>(object);
		if (globo != nullptr && globo->Hit(rect)) {
			return true;
		}


		Butterfly* mariposa = dynamic_cast<Butterfly*>(object);
		if (mariposa != nullptr) {
			mariposa->Hit(rect);
		}

		Reward* premio = dynamic_cast<Reward*>(object);
		if (premio != nullptr) {
			premio->Hit(rect);
		}
	}

	return false;
}

// Implementación de los métodos de Game para manejar recompensas temporalmente hasta que se agreguen al estado del juego.
void PlayState::levelUp() {
	pendingLevelUp = true;
}

void PlayState::slowDown()
{
	slowDownTimer = Game::SLOW_DOWN_DURATION;
}

void PlayState::addExtraArrows(int amount) {
	if (bow != nullptr) {
		bow->setFlechas(bow->getFlechas() + amount);
	}
}

void PlayState::pushObject(SceneObject* obj) {
	objetosCargados.push_back(obj);
}
