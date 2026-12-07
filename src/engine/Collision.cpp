#include "Collision.h"
#include "Block.h"
#include <math.h>

#define PLAYER_RADIUS       0.30f
#define PLAYER_EYE_HEIGHT   1.62f
#define PLAYER_HEAD         0.18f
#define COLLISION_EPSILON   0.001f

int Collision::Check(
    const BlockWorld &world,
    float x,
    float y,
    float z
)
{
    int minX, maxX;
    int minY, maxY;
    int minZ, maxZ;

    int bx, by, bz;

    float bottom;
    float top;

    bottom = y - PLAYER_EYE_HEIGHT;
    top = y + PLAYER_HEAD;

    minX = (int)floor(x - PLAYER_RADIUS);
    maxX = (int)floor(x + PLAYER_RADIUS - COLLISION_EPSILON);

    minY = (int)floor(bottom);
    maxY = (int)floor(top - COLLISION_EPSILON);

    minZ = (int)floor(z - PLAYER_RADIUS);
    maxZ = (int)floor(z + PLAYER_RADIUS - COLLISION_EPSILON);

    for (by = minY; by <= maxY; by++)
    {
        for (bz = minZ; bz <= maxZ; bz++)
        {
            for (bx = minX; bx <= maxX; bx++)
            {
                if (Block::IsSolid(
                    world.GetBlock(bx, by, bz)))
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}

int Collision::Move(
    const BlockWorld &world,
    float &x,
    float &y,
    float &z,
    float moveX,
    float moveY,
    float moveZ
)
{
    float newPosition;
    int landed = 0;

    // Movimiento en X
    newPosition = x + moveX;

    if (!Check(world, newPosition, y, z))
        x = newPosition;

    // Movimiento en Y
    newPosition = y + moveY;

    if (!Check(world, x, newPosition, z))
    {
        y = newPosition;
    }
    else if (moveY < 0.0f)
    {
        landed = 1;
    }

        // Movimiento en Z
    	newPosition = z + moveZ;

    	if (!Check(world, x, y, newPosition))
        	z = newPosition;

    	// Comprobar si el jugador esta apoyado sobre un bloque
    	if (!landed && moveY <= 0.0f)
    	{
        	if (Check(world, x, y - 0.02f, z))
            	landed = 1;
    	}

    	return landed;
}
