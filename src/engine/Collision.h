#ifndef COLLISION_H
#define COLLISION_H

#include "BlockWorld.h"

class Collision
{
public:
    static int Move(
        const BlockWorld &world,
        float &x,
        float &y,
        float &z,
        float moveX,
        float moveY,
        float moveZ
    );

private:
    static int Check(
        const BlockWorld &world,
        float x,
        float y,
        float z
    );
	    static int TryStep(
        const BlockWorld &world,
        float x,
        float &y,
        float z
    );
};

#endif
