#include "TextureManager.h"

TextureManager::TextureManager(SDL_Renderer* renderer)
{
    this->renderer = renderer;
}

TextureManager::~TextureManager()
{
    clear();
}

SDL_Texture* TextureManager::loadTexture(const std::string& path)
{
    auto it = textures.find(path);

    if (it != textures.end())
        return it->second;

    SDL_Texture* texture = IMG_LoadTexture(renderer, path.c_str());

    if (!texture)
    {
        SDL_Log("Failed to load %s : %s",
                path.c_str(),
                IMG_GetError());

        return nullptr;
    }

    textures[path] = texture;

    return texture;
}

void TextureManager::clear()
{
    for (auto& pair : textures)
        SDL_DestroyTexture(pair.second);

    textures.clear();
}