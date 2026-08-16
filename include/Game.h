#ifndef GAME_H
#define GAME_H
#include <vector>
#include "Player.h"
#include "TextureManager.h"
#include "Web.h"
#include "Hazard.h"
#include "TextManager.h"
#include <memory>

#include <SDL2/SDL.h>
#include <string>

struct FloatingText {
    std::string text;
    float x, y;
    float timer;
    float maxTime;
    SDL_Color color;
};

class Game
{
public:
    Game();
    ~Game();

    bool init();
    void run();
    void clean();

    std::vector<Web> webs;
    std::vector<std::unique_ptr<Hazard>> hazards;
    std::vector<FloatingText> floatingTexts;
    enum class GameState{
        PLAYING,
        GAME_OVER
    };

private:
    Player* player;
    TextureManager* textureManager;
    TextManager* textManager;
    SDL_Texture* hazardTexture;
    SDL_Texture* droneTexture;
    SDL_Texture* bgTexture;
    GameState gamestate;

private:
    void processEvents();
    void update(float deltaTime);
    void render();
    void handleCollisions();
    void cleanupObjects();
    void handleHazardReachesLine();
    int score;
    int highScore;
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
    float gameOverTimer;
};

#endif