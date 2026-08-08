#include "Hazard.h"

Hazard::Hazard(float x, float y, SDL_Texture* texture)
    : Entity(x, y, 50, 50)
{
    this->texture = texture;
    speed = 220.0f;
}

void Hazard::update(float dt)
{
    y += speed * dt;
}

void Hazard::render(SDL_Renderer* renderer)
{
    SDL_Rect dest =
    {
        static_cast<int>(x),
        static_cast<int>(y),
        width,
        height
    };

    SDL_RenderCopy(renderer, texture, nullptr, &dest);
}

bool Hazard::isOffScreen() const
{
    return y>600;
}

bool Hazard::reachedDangerLine() const
{
    return y + height >= 500;
}