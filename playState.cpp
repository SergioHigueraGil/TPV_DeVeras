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
#include "pauseState.h"
#include "endState.h"

class SceneObject;

PlayState::PlayState(Game* game){
	
	juego = game;

	loadLevel(to_string(nivelActual) + ".txt");
}

void PlayState::clearLevel() {

	// Se limpia la lista de los eventos (menos el bow)
	while (eventHandlers.size() > 1) {
		delete eventHandlers.back();
		eventHandlers.pop_back();
	}
	// Se limpia la lista de objetos cargados (menos el bow)
	while (objetosCargados.size() > 1) {
		delete objetosCargados.back();
		objetosCargados.pop_back();
	}

	// Bow se elimina por separado devido a que es un gameObject y un eventHandler
	// Esto funciona debido a que bow es siempre el primer objeto cargado
	if (bow != nullptr) {
		eventHandlers.pop_back();
		objetosCargados.pop_back();
		delete bow;
	}

	// Se reinician las variables cruciales del juego
	numGlobosCargados = 0;
	numFlechasCargadas = 0;
	puntuacionActual = 0;
}

float PlayState::rando_rng(float menor, float mayor) {
	//Randzomiza el globo
	gen.seed(rd());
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
	if (!archivo.is_open()) throw FileNotFound(n);

	int línea = 0;
	try {

		clearLevel(); // Limpia y elimina todos los objetos cargados

		// Antes de nada, crear el arco y la barra de información
		//Crea el arco
		Point2D<> posArco(100.f, 300.f);
		Rectangle Arco(posArco, 64.f, 64.f);
		Vector2D<> velArco(0.f, 0.f);

		bow = new Bow(Arco, velArco, flechasIniciales, true, juego->getTexture(Game::TextureName::BOW), juego, this);
		objetosCargados.push_back(bow);
		addEventListener(bow);

		//Crea la infobar
		infoBar = new InfoBar(0.f, 0.f, (float)Game::WINDOW_WIDTH, 50.f, juego->getTexture(Game::TextureName::DIGITS), juego, this);

		objetosCargados.push_back(infoBar);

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
		throw FileFormatError(n, línea);
	}


	return true;
}

void PlayState::loadSaveFile(const string& n) {
	ifstream archivo(n);

	if (!archivo.is_open()) throw std::runtime_error("No se pudo abrir el archivo de nivel: " + n);

	string etiqueta;

	int linea = 0;
	try {

		clearLevel(); // Limpia y elimina todos los objetos cargados

		// Antes de nada, crear el arco y la barra de información
		//Crea el arco
		Point2D<> posArco(100.f, 300.f);
		Rectangle Arco(posArco, 64.f, 64.f);
		Vector2D<> velArco(0.f, 0.f);

		bow = new Bow(Arco, velArco, flechasIniciales, true, juego->getTexture(Game::TextureName::BOW), juego, this);

		objetosCargados.push_back(bow);

		//Crea la infobar
		infoBar = new InfoBar(0.f, 0.f, (float)Game::WINDOW_WIDTH, 50.f, juego->getTexture(Game::TextureName::DIGITS), juego, this);

		objetosCargados.push_back(infoBar);


		while (archivo >> etiqueta) {
			linea++;
			if (etiqueta == "Bow") {
				float x, y;
				int flechas;
				bool armed;
				archivo >> x >> y >> flechas >> armed;
				if (bow != nullptr) {
					bow->setPosition(Point2D<>{x, y});
					bow->setFlechas(flechas);
					bow->setArmed(armed);
				}
			}
			else if (etiqueta == "Arrow") {
				float x, y, velX;
				archivo >> x >> y >> velX;
				Vector2D<> vel(velX, 0.f);
				Rectangle pos(Point2D<>{x, y}, 64.f, 16.f);
				objetosCargados.push_back(new Arrow(pos, vel, juego->getTexture(Game::TextureName::ARROW), this));
			}
			else if (etiqueta == "Balloon") {
				float x, y, velY;
				int color;
				archivo >> x >> y >> velY >> color;
				Vector2D<> vel(0.f, velY);
				Rectangle pos(Point2D<>{x, y}, TAM_FRAME_GLOBO_X, TAM_FRAME_GLOBO_Y);
				objetosCargados.push_back(new Balloon(pos, vel, color, juego->getTexture(Game::TextureName::BALLOON), juego, this));
			}
			else if (etiqueta == "Butterfly") {
				float x, y, velX, velY;
				archivo >> x >> y >> velX >> velY;
				Vector2D<> vel(velX, velY);
				Rectangle pos(Point2D<>{x, y}, TAM_FRAME_MARIPOSA_X, TAM_FRAME_MARIPOSA_Y);
				objetosCargados.push_back(new Butterfly(pos, vel, 0 /* Color por defecto */, juego->getTexture(Game::TextureName::BUTTERFLY), this));
			}
			else if (etiqueta == "Reward") {
				float x, y;
				int type;
				archivo >> x >> y >> type;
				Rectangle pos(Point2D<>{x, y}, 32.f, 32.f); // Tamaño de la recompensa
				objetosCargados.push_back(new Reward(pos, static_cast<Reward::Type>(type), juego->getTexture(Game::TextureName::REWARDS), this));
			}
			else if (etiqueta == "Puntuacion") archivo >> puntuacionActual;
			else if (etiqueta == "Meta") archivo >> goal;
			else if (etiqueta == "BGColor") {
				archivo >> colorFondoJuego.r >> colorFondoJuego.g >> colorFondoJuego.b;
				colorFondoJuego.a = 255;
			}
		}
	}
	catch (...) {
		throw new FileFormatError(n, linea);
	}
}

void PlayState::saveGame(const std::string& n) {

	std::string path = n;
	if (path.size() < 4 || path.substr(path.size() - 4) != ".txt") {
		path += ".txt";
	}

	std::ofstream archivo(path);
	qweqw
	for (auto it = objetosCargados.begin(); it != objetosCargados.end(); ++it) {

		// Guardar la información de cada objeto en el archivo
		if (dynamic_cast<Bow*>(*it)) {
			archivo << "Bow " << bow->getX() << " " << bow->getY() << " " << bow->getFlechas() << " " << bow->isArmed() << endl;
		}
		else if (dynamic_cast<Arrow*>(*it)) {
			archivo << "Arrow " << dynamic_cast<Arrow*>(*it)->getX() << " " << dynamic_cast<Arrow*>(*it)->getY() << " " << dynamic_cast<Arrow*>(*it)->getVelX() << endl;
		}
		else if (dynamic_cast<Balloon*>(*it)) {
			archivo << "Balloon " << dynamic_cast<Balloon*>(*it)->getX() << " " << dynamic_cast<Balloon*>(*it)->getY() << " " << dynamic_cast<Balloon*>(*it)->getVelY() << " " << dynamic_cast<Balloon*>(*it)->getColor() << endl;
		}
		else if (dynamic_cast<Butterfly*>(*it)) {
			archivo << "Butterfly " << dynamic_cast<Butterfly*>(*it)->getX() << " " << dynamic_cast<Butterfly*>(*it)->getY() << " " << dynamic_cast<Butterfly*>(*it)->getVelX() << " " << dynamic_cast<Butterfly*>(*it)->getVelY() << endl;
		}
		else if (dynamic_cast<Reward*>(*it)) {
			archivo << "Reward " << dynamic_cast<Reward*>(*it)->getX() << " " << dynamic_cast<Reward*>(*it)->getY() << " " << dynamic_cast<Reward*>(*it)->getType() << endl;
		}
	}
	archivo << "Puntuacion " << puntuacionActual << endl;
	archivo << "Meta " << goal << endl;

	archivo << "BGColor " << colorFondoJuego.r << " " << colorFondoJuego.g << " " << colorFondoJuego.b << endl;
}

void PlayState::render() const {

	//Renderiza el fondo
	SDL_SetRenderDrawColor(juego->getRenderer(), colorFondoJuego.r, colorFondoJuego.g, colorFondoJuego.b, colorFondoJuego.a);

	SDL_RenderClear(juego->getRenderer());

	// Renderiza todos los objetos cargados
	GameState::render();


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
		try {
			loadLevel(to_string(nivelActual) + ".txt");
		}
		catch (const FileNotFound& e) {
			juego->replaceState(new EndState(juego, nivelActual - 1, puntuacionActual));
			return true;
		}
	}
	// El arco no tiene flechas y no quedan flechas en el aire
	else if (bow->getFlechas() == 0 && numFlechasCargadas <= 0) {
		juego->replaceState(new EndState(juego, nivelActual, puntuacionActual));
		return true;
	}
	
	if (exit) return false;
	return true;
}

void PlayState::handleEvent(const SDL_Event& event) {
	GameState::handleEvent(event);

	if (bow != nullptr) {
		bow->handleEvent(event);
	}

	if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
		juego->pushState(new PauseState(juego, this));
	}

	// Eventos de carga y guardado de partida
	if (event.type == SDL_EVENT_KEY_DOWN) {

		if (event.key.key == SDLK_O &&
			(event.key.mod & SDL_KMOD_CTRL)) {
			loadSaveFile("savefile.txt");
		}

		if (event.key.key == SDLK_S &&
			(event.key.mod & SDL_KMOD_CTRL)) {
			saveGame("savefile.txt");
		}
	}
}

void PlayState::pushArrow(Arrow* flecha) {
	objetosCargados.push_back(flecha);
}

bool PlayState::checkCollision(const Rectangle& rect, int globosExplotados)
{
	//Comprueba la colisión
	for (GameObject* object : objetosCargados) {
		Balloon* globo = dynamic_cast<Balloon*>(object);
		if (globo != nullptr && globo->Hit(rect)) {
			globo->setCombo(globosExplotados);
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
