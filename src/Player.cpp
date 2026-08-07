#include "Player.h"

Player::Player(SDL_Texture* texture)
{
    this->texture = texture;

    width = 64;
    height = 64;

    x = 400 - width / 2;
    y = 500;

    speed = 400.0f;
}
void Player::moveLeft(float dt)
{
    x -= speed * dt;

    if (x < 0)
        x = 0;
}
void Player::moveRight(float dt)
{
    x += speed * dt;

    if (x > 800 - width)
        x = 800 - width;
}
void Player::update(float dt)
{
}
void Player::render(SDL_Renderer* renderer)
{
    SDL_Rect dest =
    {
        static_cast<int>(x),
        static_cast<int>(y),
        width,
        height
    };

    SDL_RenderCopy(renderer,
                   texture,
                   nullptr,
                   &dest);
}

float Player::getX() const
{
    return x;
}

float Player::getY() const
{
    return y;
}

int Player::getWidth() const
{
    return width;
}