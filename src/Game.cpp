#include "Game.h"
#include "CollisionManager.h"
#include <algorithm>
#include <SDL2/SDL_ttf.h>
#include <string>

Game::Game()
    : window(nullptr),
      renderer(nullptr),
      hazardTexture(nullptr),
      isRunning(false),
      windowWidth(800),
      windowHeight(600),
      spawnTimer(0.0f),
      spawnInterval(1.0f),
      score(0),
      textManager(nullptr),
      lives(3)
{
}

Game::~Game()
{
}

bool Game::init()
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
        return false;
    
    if (TTF_Init() == -1)
    {
        SDL_Log("Failed to initialize SDL_ttf: %s", TTF_GetError());
        return false;
    }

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

    textManager = new TextManager(renderer);
    if (!textManager->loadFont(
            "assets/fonts/game_font.ttf",
            24))
    {
        return false;
    }

    SDL_Texture* playerTexture =
    textureManager->loadTexture("assets/images/spiderman.png");

    hazardTexture =textureManager->loadTexture("assets/images/bomb.png");
    player = new Player(playerTexture);

    return true;
}

void Game::handleCollisions()
{
    std::vector<bool> webHit(webs.size(), false);
    std::vector<bool> hazardHit(hazards.size(), false);

    for (int i = 0; i < webs.size(); i++)
    {
        for (int j = 0; j < hazards.size(); j++)
        {
            if (!hazardHit[j] && CollisionManager::checkCollision(webs[i], hazards[j]))
            {
                webHit[i] = true;
                hazardHit[j] = true;

                score++;
            }
        }
    }

    std::vector<Web> remainingWebs;

    for (int i = 0; i < webs.size(); i++)
    {
        if (!webHit[i])
            remainingWebs.push_back(webs[i]);
    }

    std::vector<Hazard> remainingHazards;

    for (int i = 0; i < hazards.size(); i++)
    {
        if (!hazardHit[i])
            remainingHazards.push_back(hazards[i]);
    }

    webs = std::move(remainingWebs);
    hazards = std::move(remainingHazards);
}

void Game::cleanupObjects()
{
    webs.erase(
        std::remove_if(
            webs.begin(),
            webs.end(),
            [](const Web& web)
            {
                return web.isOffScreen();
            }),
        webs.end()
    );

    hazards.erase(
        std::remove_if(
            hazards.begin(),
            hazards.end(),
            [](const Hazard& hazard)
            {
                return hazard.isOffScreen();
            }),
        hazards.end()
    );
}

void Game::processEvents()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
            isRunning = false;

        if (event.type == SDL_KEYDOWN)
        {
            if (event.key.keysym.scancode == SDL_SCANCODE_SPACE)
            {
                float webX =
                    player->getX() + player->getWidth() / 2.0f - 4;

                float webY =
                    player->getY();

                webs.emplace_back(webX, webY);
            }
        }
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

    for (auto& web : webs)
    {
        web.update(dt);
    }

    webs.erase(
        std::remove_if(
            webs.begin(),
            webs.end(),
            [](const Web& web)
            {
                return web.isOffScreen();
            }),
        webs.end()
    );

    hazards.erase(
        std::remove_if(
            hazards.begin(),
            hazards.end(),
            [](const Hazard& h)
            {
                return h.isOffScreen();
            }),
        hazards.end()
    );

    spawnTimer += dt;

    if (spawnTimer >= spawnInterval)
    {
        spawnTimer = 0.0f;

        float x = rand() % (windowWidth - 50);

        hazards.emplace_back(
            x,
            -50,
            hazardTexture
        );
    }

    for (auto& hazard : hazards)
    {
        hazard.update(dt);
    }

    handleCollisions();

    cleanupObjects();

    // std::vector<bool> webDestroyed(webs.size(), false);
    // std::vector<bool> hazardDestroyed(hazards.size(), false);

    // for (int i = 0; i < webs.size(); i++)
    // {
    //     for (int j = 0; j < hazards.size(); j++)
    //     {
    //         if (CollisionManager::checkCollision(webs[i], hazards[j]))
    //         {
    //             webDestroyed[i]=true;
    //             hazardDestroyed[j]=true;
    //         }
    //     }
    // }

    // std::vector<Web> remainingWebs;
    // for (int i = 0; i < webs.size(); i++)
    // {
    //     if (!webDestroyed[i])
    //     {
    //         remainingWebs.push_back(webs[i]);
    //     }
    // }
    // webs = std::move(remainingWebs);

    // std::vector<Hazard> remainingHazards;
    // for (int i = 0; i < hazards.size(); i++)
    // {
    //     if (!hazardDestroyed[i])
    //     {
    //         remainingHazards.push_back(hazards[i]);
    //     }
    // }
    // hazards = std::move(remainingHazards);
}
void Game::render()
{
    SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255);
    SDL_RenderClear(renderer);

    player->render(renderer);
    for(auto& web: webs){
        web.render(renderer);
    }
    for (auto& hazard : hazards)
    {
        hazard.render(renderer);
    }

    textManager->renderText(
        "SCORE: "+std::to_string(score),
        20,
        20
    );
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
    delete textureManager;
    delete textManager;
    delete player;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    TTF_Quit();
    SDL_Quit();
}