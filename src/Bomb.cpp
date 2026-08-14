#include "Bomb.h"

Bomb::Bomb(float x, float y, SDL_Texture* texture)
    : Hazard(x, y, texture)
{
    // Slow speed
    speed = 80.0f;
}

int Bomb::getPoints() const
{
    return 1;
}
