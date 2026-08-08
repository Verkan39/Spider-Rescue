#include "CollisionManager.h"

bool CollisionManager::checkCollision(
    const Web& web,
    const Hazard& hazard
)
{
    SDL_Rect webBounds = web.getBounds();
    SDL_Rect hazardBounds = hazard.getBounds();

    return SDL_HasIntersection(
        &webBounds,
        &hazardBounds
    );
}