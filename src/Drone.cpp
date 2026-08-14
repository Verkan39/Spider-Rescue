#include "Drone.h"

Drone::Drone(float x, float y, SDL_Texture* texture)
    : Hazard(x, y, texture)
{
    // Fast speed
    speed = 150.0f;
}

int Drone::getPoints() const
{
    return 3;
}
