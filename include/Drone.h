#ifndef DRONE_H
#define DRONE_H

#include "Hazard.h"

class Drone : public Hazard
{
public:
    Drone(float x, float y, SDL_Texture* texture);
    int getPoints() const override;
};

#endif
