#pragma once

#include <SDL3/SDL.h>
#include "gameObject.h"
#include "playState.h"

class Game;
class Texture;

class InfoBar : public SceneObject {
private:
	Game* juego;
    SDL_FRect Recta;
    SDL_Color Fondo;
    Texture* Digitos;
    int flechas;
    int puntos;

public:
    //Crea lla infobar con sus parametros
    InfoBar(float x, float y, float ancho, float alto, Texture* digitsTex, Game* game, PlayState* state);
    ~InfoBar();

    //Renderiza la infobar
    void render() const override;
    bool update(float dt) override;
};
