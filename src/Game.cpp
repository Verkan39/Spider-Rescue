#include "Game.h"
#include "CollisionManager.h"
#include "Bomb.h"
#include "Drone.h"
#include <algorithm>
#include <SDL2/SDL_ttf.h>
#include <string>

Game::Game()
    : window(nullptr),
      renderer(nullptr),
      hazardTexture(nullptr),
      droneTexture(nullptr),
      bgTexture(nullptr),
      isRunning(false),
      windowWidth(800),
      windowHeight(600),
      spawnTimer(0.0f),
      spawnInterval(2.5f),
      gameOverTimer(0.0f),
      score(0),
      highScore(0),
      textManager(nullptr),
      lives(3),
      gamestate(GameState::PLAYING)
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
    droneTexture = textureManager->loadTexture("assets/images/drone.png");
    bgTexture = textureManager->loadTexture("assets/images/bg.jpg");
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
            if (!hazardHit[j] && CollisionManager::checkCollision(webs[i], *hazards[j]))
            {
                webHit[i] = true;
                hazardHit[j] = true;

                int pts = hazards[j]->getPoints();
                score += pts;
                if (score > highScore) {
                    highScore = score;
                }
                floatingTexts.push_back({"+" + std::to_string(pts), hazards[j]->getX(), hazards[j]->getY(), 0.0f, 1.0f, {0, 255, 0, 255}});
            }
        }
    }

    std::vector<Web> remainingWebs;

    for (int i = 0; i < webs.size(); i++)
    {
        if (!webHit[i])
            remainingWebs.push_back(webs[i]);
    }

    std::vector<std::unique_ptr<Hazard>> remainingHazards;

    for (int i = 0; i < hazards.size(); i++)
    {
        if (!hazardHit[i])
            remainingHazards.push_back(std::move(hazards[i]));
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
            [](const std::unique_ptr<Hazard>& hazard)
            {
                return hazard->isOffScreen();
            }),
        hazards.end()
    );
}

void Game::restartGame(){
    score=0;
    lives=3;
    gamestate=GameState::PLAYING;
    webs.clear();
    hazards.clear();
    floatingTexts.clear();
    spawnTimer=0.0f;
    spawnInterval=2.5f;
    gameOverTimer=0.0f;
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
            if(gamestate==GameState::GAME_OVER){
                if(gameOverTimer >= 15.0f && (event.key.keysym.sym==SDLK_r || event.key.keysym.sym==SDLK_SPACE)){
                    restartGame();
                }
            }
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

void Game::handleHazardReachesLine()
{
    hazards.erase(
        std::remove_if(
            hazards.begin(),
            hazards.end(),
            [this](const std::unique_ptr<Hazard>& hazard)
            {
                if (hazard->reachedDangerLine())
                {
                    lives--;
                    floatingTexts.push_back({"-1 Life", hazard->getX(), hazard->getY(), 0.0f, 1.0f, {255, 0, 0, 255}});

                    SDL_Log(
                        "Hazard reached the line! Lives: %d",
                        lives
                    );
                    if(lives<=0){
                        gamestate=GameState::GAME_OVER;
                    }

                    return true;
                }

                return false;
            }),
        hazards.end()
    );
}

void Game::update(float dt)
{
    if(gamestate==GameState::GAME_OVER) {
        gameOverTimer += dt;
        return;
    }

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
            [](const std::unique_ptr<Hazard>& h)
            {
                return h->isOffScreen();
            }),
        hazards.end()
    );

    spawnTimer += dt;

    if (spawnInterval > 0.5f) {
        spawnInterval -= 0.05f * dt;
    }

    if (spawnTimer >= spawnInterval)
    {
        spawnTimer = 0.0f;

        float x = rand() % (windowWidth - 50);

        if (rand() % 2 == 0) {
            hazards.push_back(std::make_unique<Bomb>(x, -50, hazardTexture));
        } else {
            hazards.push_back(std::make_unique<Drone>(x, -50, droneTexture));
        }
    }

    for (auto& hazard : hazards)
    {
        hazard->update(dt);
    }

    for (auto& ft : floatingTexts) {
        ft.y -= 30.0f * dt;
        ft.timer += dt;
    }
    floatingTexts.erase(
        std::remove_if(floatingTexts.begin(), floatingTexts.end(),
            [](const FloatingText& ft) { return ft.timer >= ft.maxTime; }),
        floatingTexts.end()
    );
    handleCollisions();
    handleHazardReachesLine();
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
    
    if (bgTexture) {
        SDL_RenderCopy(renderer, bgTexture, nullptr, nullptr);
    }
    
    SDL_Color yellow = {255, 255, 0, 255};
    SDL_Color red = {255, 0, 0, 255};

    if (gamestate == GameState::GAME_OVER)
    {
        textManager->renderText(
            "GAME OVER",
            300,
            200,
            red
        );

        textManager->renderText(
            "SCORE: " + std::to_string(score),
            320,
            240,
            yellow
        );

        textManager->renderText(
            "MAX SCORE: " + std::to_string(highScore),
            320,
            280,
            yellow
        );

        if (gameOverTimer < 15.0f) {
            textManager->renderText(
                "COOLDOWN: " + std::to_string(static_cast<int>(15.0f - gameOverTimer)) + "s",
                300,
                320,
                yellow
            );
        } else {
            textManager->renderText(
                "PRESS R OR SPACE TO RESTART",
                220,
                320,
                yellow
            );
        }
    }
    else{

        player->render(renderer);
        for(auto& web: webs){
            web.render(renderer);
        }
        for (auto& hazard : hazards)
        {
            hazard->render(renderer);
        }
        for (const auto& ft : floatingTexts) {
            textManager->renderText(ft.text, static_cast<int>(ft.x), static_cast<int>(ft.y), ft.color);
        }

        textManager->renderText(
            "SCORE: "+std::to_string(score),
            20,
            20,
            yellow
        );
        textManager->renderText(
            "MAX SCORE: "+std::to_string(highScore),
            20,
            50,
            yellow
        );
        textManager->renderText(
            "LIVES: "+std::to_string(lives),
            20,
            80,
            yellow
        );
    }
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