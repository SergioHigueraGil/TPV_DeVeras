#pragma once
#include <random>
#include "gameState.h"
#include "bow.h"
#include "infobar.h"
#include "arrow.h"
#include "balloon.h"

class SceneObject;

// TOADD: lista de objetos de escena y colision
class PlayState : public GameState {
private:
	// Segunda lista de objetos redundante a la de gameState.
	list<SceneObject*> objetosCargadosJuego;

	//Puntuación
	int puntuacionActual = 0;

	//Cuentas de objetos cargados
	int numFlechasCargadas = 0;
	int numGlobosCargados = 0;

	int numMariposasIniciales = 0;

	// Elemenetos de juego (se eliminarán en el futuro)
	Bow* bow = nullptr;
	InfoBar* infoBar = nullptr;

	//Datos que extraer de mi archivo
	int nivelActual = 1;
	bool pendingLevelUp = false;
	SDL_Color colorFondoJuego;
	int flechasIniciales;
	int balDelay;
	int balpoints;
	int goal;
	float slowDownTimer = 0.0f;

	// Variable de seguimiento de tiempo
	float time;

	// Elementos aleatorios
	std::random_device rd;
	std::mt19937_64 gen;
	float rando;

	//Carga el archivo
	bool loadLevel(const std::string& archivo);
	
	// Limpia el nivel
	void clearLevel();

public:
	PlayState(Game* game);
	virtual ~PlayState() = default;

	bool update(float delta) override;
	void render() const override; // Ver con el profe
	void handleEvent(const SDL_Event& event) override; // Esto tambn
	//void eventListener(const SDL_Event& event) override;
	//void addObject() override;

	int getPuntuacion() const;
	int getFlechas() const;

	// Comprueba si hay algún objeto colocado en ese rectángulo
	bool checkCollision(const Rectangle& rect, int globosExplotados = 0);

	// Sumador de puntos por globo
	void sumarPuntosGlobo(int globosPrevios = 0);;

	//Sumador de flechas cargadas
	void sumarFlechasCargadas();

	// Restador de flechas cargadas
	void restarFlechasCargadas();

	void restarGlobosCargados();

	//Restador de puntos por mariposa
	void restarPuntosMariposa(int puntos);

	//Generador de numeros aleatorios
	float rando_rng(float menor, float mayor);

	void levelUp();
	void addExtraArrows(int amount);


	void addObject(SceneObject* obj);

	void slowDown();

	// Carga archivo de guardado
	void loadSaveFile(const std::string& archivo);
	// Guarda en archivo de guardado
	void saveGame(const std::string& path);

	void removeObject(std::list<SceneObject*>::iterator it);
};
