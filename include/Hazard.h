#ifndef HAZARD_H
#define HAZARD_H

#include "Entity.h"
#include <SDL2/SDL.h>

class Hazard : public Entity
{
public:
    Hazard(float x, float y, SDL_Texture* texture);
    virtual ~Hazard() = default;

    void update(float dt) override;
    void render(SDL_Renderer* renderer) override;

    bool isOffScreen() const;
    bool reachedDangerLine() const;
    
    virtual int getPoints() const = 0;

protected:
    SDL_Texture* texture;
    float speed;
};

#endif