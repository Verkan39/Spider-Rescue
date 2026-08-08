#include "TextManager.h"

TextManager::TextManager(SDL_Renderer* renderer)
    : renderer(renderer),
      font(nullptr)
{
}

TextManager::~TextManager()
{
    if (font)
    {
        TTF_CloseFont(font);
    }
}

bool TextManager::loadFont(
    const std::string& path,
    int fontSize
)
{
    font = TTF_OpenFont(path.c_str(), fontSize);

    if (!font)
    {
        SDL_Log(
            "Failed to load font: %s",
            TTF_GetError()
        );

        return false;
    }

    return true;
}

void TextManager::renderText(
    const std::string& text,
    int x,
    int y
)
{
    if (!font)
        return;

    SDL_Color white = {255, 255, 255, 255};

    SDL_Surface* surface =
        TTF_RenderText_Solid(
            font,
            text.c_str(),
            white
        );

    if (!surface)
    {
        SDL_Log(
            "Failed to render text: %s",
            TTF_GetError()
        );

        return;
    }

    SDL_Texture* texture =
        SDL_CreateTextureFromSurface(
            renderer,
            surface
        );

    if (!texture)
    {
        SDL_FreeSurface(surface);
        return;
    }

    SDL_Rect destination =
    {
        x,
        y,
        surface->w,
        surface->h
    };

    SDL_RenderCopy(
        renderer,
        texture,
        nullptr,
        &destination
    );

    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}