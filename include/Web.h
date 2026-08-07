#ifndef WEB_H
#define WEB_H

#include <SDL2/SDL.h>

class Web
{
public:
    Web(float x, float y);

    void update(float dt);
    void render(SDL_Renderer* renderer);

    bool isOffScreen() const;

private:
    float x;
    float y;

    float speed;

    int width;
    int height;
};

#endif