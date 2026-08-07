#include "Game.h"

Game::Game()
    : window(nullptr),
      renderer(nullptr),
      isRunning(false),
      windowWidth(800),
      windowHeight(600)
{
}

Game::~Game()
{
}

bool Game::init()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
        return false;
    
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
    {
        SDL_Log("Failed to initialize SDL_image: %s", IMG_GetError());
        return false;
    }

    window = SDL_CreateWindow(
        "Spider Rescue",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        windowWidth,
        windowHeight,
        SDL_WINDOW_SHOWN
    );

    if (!window)
        return false;

    renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    if (!renderer)
        return false;

    isRunning = true;

    textureManager = new TextureManager(renderer);

    SDL_Texture* playerTexture =
    textureManager->loadTexture("assets/images/spiderman.png");

    player = new Player(playerTexture);

    return true;
}

void Game::processEvents()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
            isRunning = false;
    }
}

void Game::update(float dt)
{
    const Uint8* keyboard = SDL_GetKeyboardState(nullptr);

    if (keyboard[SDL_SCANCODE_LEFT])
        player->moveLeft(dt);

    if (keyboard[SDL_SCANCODE_RIGHT])
        player->moveRight(dt);

    player->update(dt);
}
void Game::render()
{
    SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255);
    SDL_RenderClear(renderer);

    player->render(renderer);

    SDL_RenderPresent(renderer);
}

void Game::run()
{
    Uint32 previousTime = SDL_GetTicks();

    while (isRunning)
    {
        Uint32 currentTime = SDL_GetTicks();

        float deltaTime =
            (currentTime - previousTime) / 1000.0f;

        previousTime = currentTime;

        processEvents();

        update(deltaTime);

        render();
    }
}

void Game::clean()
{
    delete player;
    delete textureManager;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
}