#include "mainMenuState.h"
#include "game.h"
#include "label.h"
#include "button.h"
#include "playState.h"

MainMenuState::MainMenuState(Game* game)
{
    juego = game;

    // 1. Fondo del menú
    Rectangle bgRect(Point2D<>(0.0f, 0.0f), (float)Game::WINDOW_WIDTH, (float)Game::WINDOW_HEIGHT);
    addObject(new Label(bgRect, juego->getTexture(Game::MENU_BACKGROUND), this));

    // 2. Cuadro de diálogo reutilizable para cargar partida
    fileDialog = new FileDialog(this, Game::SAVEFILE_ROOT);
    fileDialog->addFilter("Partidas guardadas", "txt");
    addObject(fileDialog);

    // 3. Botón Nueva Partida
    Button* btnNew = new Button(Rectangle(Point2D<>(CENTER_X, START_Y), BTN_WIDTH, BTN_HEIGHT),
        juego->getTexture(Game::BTN_NUEVA_PARTIDA), this);
    btnNew->connect([this]() {
        juego->replaceState(new PlayState(juego));
        });
    addObject(btnNew);
    addEventListener(btnNew);

    // 4. Botón Cargar Partida
    Button* btnLoad = new Button(Rectangle(Point2D<>(CENTER_X, START_Y + SPACING_Y), BTN_WIDTH, BTN_HEIGHT),
        juego->getTexture(Game::BTN_CARGAR), this);
    btnLoad->connect([this]() {
        fileDialog->openFile([this](std::string path) {
            PlayState* loadedGame = new PlayState(juego);
            loadedGame->loadSaveFile(path);
            juego->replaceState(loadedGame);
            });
        });
    addObject(btnLoad);
    addEventListener(btnLoad);

    // 5. Botón Salir
    Texture* texExit = juego->getTexture(Game::BTN_SALIR);
    float wExit = BTN_HEIGHT * texExit->getAspectRatio();
    Button* btnExit = new Button(Rectangle(Point2D<>((Game::WINDOW_WIDTH - wExit) / 2.0f, START_Y + SPACING_Y * 2), wExit, BTN_HEIGHT),
        texExit, this);

    btnExit->connect([this]() {
        juego->popState();
        });
    addObject(btnExit);
    addEventListener(btnExit);
}
