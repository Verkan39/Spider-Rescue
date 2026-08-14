#ifndef BOMB_H
#define BOMB_H

#include "Hazard.h"

class Bomb : public Hazard
{
public:
    Bomb(float x, float y, SDL_Texture* texture);
    int getPoints() const override;
};

#endif
