#ifndef WEB_H
#define WEB_H
#include "Entity.h"
#include <SDL2/SDL.h>

class Web : public Entity
{
public:
    Web(float x, float y);

    void update(float dt) override;
    void render(SDL_Renderer* renderer) override;

    bool isOffScreen() const;

private:

    float speed;
};

#endif