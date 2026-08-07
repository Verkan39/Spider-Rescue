#ifndef PLAYER_H
#define PLAYER_H

#include <SDL2/SDL.h>

class Player
{
public:
    Player(SDL_Texture* texture);

    void moveLeft(float dt);
    void moveRight(float dt);

    void update(float dt);
    void render(SDL_Renderer* renderer);
    float getX() const;
    float getY() const;
    int getWidth() const;

private:
    float x;
    float y;

    float speed;

    int width;
    int height;
    SDL_Texture* texture;
};

#endif