#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include <string>
#include <unordered_map>

class TextureManager
{
public:
    TextureManager(SDL_Renderer* renderer);
    ~TextureManager();

    SDL_Texture* loadTexture(const std::string& path);

    void clear();

private:
    SDL_Renderer* renderer;

    std::unordered_map<std::string, SDL_Texture*> textures;
};

#endif