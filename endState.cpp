#include "endState.h"
#include "mainMenuState.h"
#include "game.h"
#include "label.h"
#include "button.h"
#include <string>

EndState::EndState(Game* game, int levelReached, int scoreObtained)
    : finalLevel(levelReached), finalScore(scoreObtained)
{
    juego = game;

    // 1. Fondo del menú
    Rectangle bgRect(Point2D<>(0.0f, 0.0f), (float)Game::WINDOW_WIDTH, (float)Game::WINDOW_HEIGHT);
    addObject(new Label(bgRect, juego->getTexture(Game::MENU_BACKGROUND), this));

    // 2. Rótulos "Nivel:" y "Puntuación:"
    addObject(new Label(Rectangle(Point2D<>(220.0f, 180.0f), LBL_WIDTH, LBL_HEIGHT),
        juego->getTexture(Game::LBL_NIVEL), this));

    addObject(new Label(Rectangle(Point2D<>(220.0f, 240.0f), LBL_WIDTH, LBL_HEIGHT),
        juego->getTexture(Game::LBL_PUNTUACION), this));

    // 3. Botón Volver al Menú Principal
    Button* btnMenu = new Button(Rectangle(Point2D<>(280.0f, 330.0f), BTN_WIDTH, BTN_HEIGHT),
        juego->getTexture(Game::BTN_VOLVER_MENU), this);
    btnMenu->connect([this]() {
        juego->replaceState(new MainMenuState(juego));
        });
    addObject(btnMenu);
    addEventListener(btnMenu);

    // 4. Botón Salir
    Texture* texExit = juego->getTexture(Game::BTN_SALIR);
    float wExit = BTN_HEIGHT * texExit->getAspectRatio();
    Button* btnExit = new Button(Rectangle(Point2D<>((Game::WINDOW_WIDTH - wExit) / 2.0f, 400.0f), wExit, BTN_HEIGHT),
        texExit, this);

    btnExit->connect([this]() {
        juego->popState();
        });
    addObject(btnExit);
    addEventListener(btnExit);
}

bool EndState::update(float delta)
{
    return GameState::update(delta);
}

void EndState::render() const
{
    GameState::render();

    renderNumber(finalLevel, 420.0f, 185.0f);
    renderNumber(finalScore, 420.0f, 245.0f);
}

void EndState::handleEvent(const SDL_Event& event)
{
    GameState::handleEvent(event);
}

void EndState::renderNumber(int number, float startX, float y) const
{
    Texture* digitsTex = juego->getTexture(Game::DIGITS);
    if (digitsTex == nullptr) return;

    std::string numStr = std::to_string(number);
    for (size_t i = 0; i < numStr.size(); ++i) {
        int digit = numStr[i] - '0';
        SDL_FRect dest = { startX + i * DIGIT_SIZE, y, DIGIT_SIZE, DIGIT_SIZE };
        digitsTex->renderFrame(dest, 0, digit);
    }
}
