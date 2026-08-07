#ifndef PLAYER_H
#define PLAYER_H
#include "Entity.h"

#include <SDL2/SDL.h>

class Player : public Entity
{
public:
    Player(SDL_Texture* texture);

    void moveLeft(float dt);
    void moveRight(float dt);

    void update(float dt) override;
    void render(SDL_Renderer* renderer) override;

private:

    float speed;
    SDL_Texture* texture;
};

#endif