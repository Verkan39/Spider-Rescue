#ifndef COLLISION_MANAGER_H
#define COLLISION_MANAGER_H

#include "Web.h"
#include "Hazard.h"

class CollisionManager
{
public:
    static bool checkCollision(
        const Web& web,
        const Hazard& hazard
    );
};

#endif