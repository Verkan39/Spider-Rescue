#ifndef ENTITY_H
#define ENTITY_H

#include <SDL2/SDL.h>

class Entity
{
public:
    Entity(float x, float y, int width, int height);
    virtual ~Entity() = default;

    virtual void update(float dt) = 0;
    virtual void render(SDL_Renderer* renderer) = 0;

    SDL_Rect getBounds() const;

    float getX() const;
    float getY() const;

    int getWidth() const;
    int getHeight() const;

protected:
    float x;
    float y;

    int width;
    int height;
};

#endif