#include "pauseState.h"
#include "mainMenuState.h"
#include "playState.h"
#include "game.h"
#include "label.h"
#include "button.h"

PauseState::PauseState(Game* game, PlayState* activePlayState)
    : playState(activePlayState)
{
    juego = game;

    // 1. Fondo del menú
    Rectangle bgRect(Point2D<>(0.0f, 0.0f), (float)Game::WINDOW_WIDTH, (float)Game::WINDOW_HEIGHT);
    addObject(new Label(bgRect, juego->getTexture(Game::MENU_BACKGROUND), this));

    // 2. Cuadro de diálogo reutilizable para guardar y cargar
    fileDialog = new FileDialog(this, Game::SAVEFILE_ROOT);
    fileDialog->addFilter("Partidas guardadas", "txt");
    addObject(fileDialog);

    // 3. Botón Continuar
    Texture* texResume = juego->getTexture(Game::BTN_CONTINUAR);
    float wResume = BTN_HEIGHT * texResume->getAspectRatio();
    Button* btnResume = new Button(Rectangle(Point2D<>((Game::WINDOW_WIDTH - wResume) / 2.0f, START_Y), wResume, BTN_HEIGHT),
        texResume, this);

    btnResume->connect([this]() {
        juego->popState();
        });
    addObject(btnResume);
    addEventListener(btnResume);

    // 4. Botón Guardar Partida
    Button* btnSave = new Button(Rectangle(Point2D<>(CENTER_X, START_Y + SPACING_Y), BTN_WIDTH, BTN_HEIGHT),
        juego->getTexture(Game::BTN_GUARDAR), this);
    btnSave->connect([this]() {
        fileDialog->saveFile([this](std::string path) {
            playState->saveGame(path);
            });
        });
    addObject(btnSave);
    addEventListener(btnSave);

    // 5. Botón Cargar Partida
    Button* btnLoad = new Button(Rectangle(Point2D<>(CENTER_X, START_Y + SPACING_Y * 2), BTN_WIDTH, BTN_HEIGHT),
        juego->getTexture(Game::BTN_CARGAR), this);
    btnLoad->connect([this]() {
        fileDialog->openFile([this](std::string path) {
            playState->loadSaveFile(path);
            juego->popState();
            });
        });
    addObject(btnLoad);
    addEventListener(btnLoad);

    // 6. Botón Volver al Menú Principal
    Button* btnMenu = new Button(Rectangle(Point2D<>(CENTER_X, START_Y + SPACING_Y * 3), BTN_WIDTH, BTN_HEIGHT),
        juego->getTexture(Game::BTN_VOLVER_MENU), this);
    btnMenu->connect([this]() {
        juego->popState();
        juego->replaceState(new MainMenuState(juego));
        });
    addObject(btnMenu);
    addEventListener(btnMenu);
}

bool PauseState::update(float delta)
{
    return GameState::update(delta);
}

void PauseState::render() const
{
    GameState::render();
}

void PauseState::handleEvent(const SDL_Event& event)
{
    GameState::handleEvent(event);

    // Si se vuelve a pulsar Escape estando en pausa, se reanuda la partida
    if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
        juego->popState();
    }
}
