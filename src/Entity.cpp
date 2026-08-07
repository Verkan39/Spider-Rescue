#include "Entity.h"

Entity::Entity(float x, float y, int width, int height)
    : x(x),
      y(y),
      width(width),
      height(height)
{
}

SDL_Rect Entity::getBounds() const
{
    return SDL_Rect{
        static_cast<int>(x),
        static_cast<int>(y),
        width,
        height
    };
}

float Entity::getX() const
{
    return x;
}

float Entity::getY() const
{
    return y;
}

int Entity::getWidth() const
{
    return width;
}

int Entity::getHeight() const
{
    return height;
}