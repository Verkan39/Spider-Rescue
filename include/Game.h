#ifndef GAME_H
#define GAME_H
#include <vector>
#include "Player.h"
#include "TextureManager.h"
#include "Web.h"
#include "Hazard.h"
#include "TextManager.h"

#include <SDL2/SDL.h>

class Game
{
public:
    Game();
    ~Game();

    bool init();
    void run();
    void clean();

    std::vector<Web> webs;
    std::vector<Hazard> hazards;
    enum class GameState{
        PLAYING,
        GAME_OVER
    };

private:
    Player* player;
    TextureManager* textureManager;
    TextManager* textManager;
    SDL_Texture* hazardTexture;
    GameState gamestate;

private:
    void processEvents();
    void update(float deltaTime);
    void render();
    void handleCollisions();
    void cleanupObjects();
    void handleHazardReachesLine();
    int score;
    void restartGame();

private:
    SDL_Window* window;
    SDL_Renderer* renderer;

    bool isRunning;

    int lives;
    int windowWidth;
    int windowHeight;
    float spawnTimer;
    float spawnInterval;
};

#endif