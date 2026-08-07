#include "Web.h"

Web::Web(float x, float y)
{
    this->x = x;
    this->y = y;

    width = 8;
    height = 30;

    speed = 700.0f;
}

void Web::update(float dt)
{
    y -= speed * dt;
}

void Web::render(SDL_Renderer* renderer)
{
    SDL_Rect rect =
    {
        static_cast<int>(x),
        static_cast<int>(y),
        width,
        height
    };

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &rect);
}

bool Web::isOffScreen() const
{
    return y + height < 0;
}