#ifndef GAME_H
#define GAME_H
#include <vector>
#include "Player.h"
#include "TextureManager.h"
#include "Web.h"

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

private:
    Player* player;
    TextureManager* textureManager;

private:
    void processEvents();
    void update(float deltaTime);
    void render();

private:
    SDL_Window* window;
    SDL_Renderer* renderer;

    bool isRunning;

    int windowWidth;
    int windowHeight;
};

#endif