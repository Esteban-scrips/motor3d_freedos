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
    int blockID;
    int orientation;

    float playerMinX, playerMaxX;
    float playerMinY, playerMaxY;
    float playerMinZ, playerMaxZ;

    float blockMinX, blockMaxX;
    float blockMinY, blockMaxY;
    float blockMinZ, blockMaxZ;

    playerMinX = x - PLAYER_RADIUS;
    playerMaxX = x + PLAYER_RADIUS;

    playerMinY = y - PLAYER_EYE_HEIGHT;
    playerMaxY = y + PLAYER_HEAD;

    playerMinZ = z - PLAYER_RADIUS;
    playerMaxZ = z + PLAYER_RADIUS;

    minX = (int)floor(playerMinX);
    maxX = (int)floor(playerMaxX - COLLISION_EPSILON);

    minY = (int)floor(playerMinY);
    maxY = (int)floor(playerMaxY - COLLISION_EPSILON);

    minZ = (int)floor(playerMinZ);
    maxZ = (int)floor(playerMaxZ - COLLISION_EPSILON);

    for (by = minY; by <= maxY; by++)
    {
        for (bz = minZ; bz <= maxZ; bz++)
        {
            for (bx = minX; bx <= maxX; bx++)
            {
                blockID = world.GetBlock(bx, by, bz);

                if (!Block::IsSolid(blockID))
                    continue;

                blockMinX = (float)bx;
                blockMaxX = (float)bx + 1.0f;

                blockMinY = (float)by;
                blockMaxY = (float)by + 1.0f;

                blockMinZ = (float)bz;
                blockMaxZ = (float)bz + 1.0f;

                if (Block::IsSlab(blockID))
                {
                    orientation =
                        world.GetOrientation(bx, by, bz);
                   
                    switch (orientation)
                    {
                        case 1:
                            blockMinY = (float)by + 0.5f;
                            break;

                        case 2:
                            blockMaxX = (float)bx + 0.5f;
                            break;

                        case 3:
                            blockMinX = (float)bx + 0.5f;
                            break;

                        case 4:
                            blockMaxZ = (float)bz + 0.5f;
                            break;

                        case 5:
                            blockMinZ = (float)bz + 0.5f;
                            break;
                        case 6:
                            blockMinX = (float)bx + 0.25f;
                            blockMaxX = (float)bx + 0.75f;
                            break;

                        case 7:
                            blockMinZ = (float)bz + 0.25f;
                            blockMaxZ = (float)bz + 0.75f;
                            break;
                        default:
                            blockMaxY = (float)by + 0.5f;
                            break;
                    }
                }

                /* Comprobar interseccion en los tres ejes */

                if (playerMaxX > blockMinX + COLLISION_EPSILON &&
                    playerMinX < blockMaxX - COLLISION_EPSILON &&
                    playerMaxY > blockMinY + COLLISION_EPSILON &&
                    playerMinY < blockMaxY - COLLISION_EPSILON &&
                    playerMaxZ > blockMinZ + COLLISION_EPSILON &&
                    playerMinZ < blockMaxZ - COLLISION_EPSILON)
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}
int Collision::TryStep(
    const BlockWorld &world,
    float x,
    float &y,
    float z
)
{
    int minX, maxX;
    int minY, maxY;
    int minZ, maxZ;

    int bx, by, bz;
    int blockID;
    int orientation;

    float feetY;
    float stepHeight;
    float bestStep;
    float candidateY;

    float blockMinX, blockMaxX;
    float blockMinY, blockMaxY;
    float blockMinZ, blockMaxZ;

    float targetY;

    feetY = y - PLAYER_EYE_HEIGHT;

    minX = (int)floor(x - PLAYER_RADIUS);
    maxX = (int)floor(x + PLAYER_RADIUS - COLLISION_EPSILON);

    minY = (int)floor(feetY);
    maxY = (int)floor(feetY + 0.5f + COLLISION_EPSILON);

    minZ = (int)floor(z - PLAYER_RADIUS);
    maxZ = (int)floor(z + PLAYER_RADIUS - COLLISION_EPSILON);

    bestStep = 0.0f;
    targetY = y;

    for (by = minY; by <= maxY; by++)
    {
        for (bz = minZ; bz <= maxZ; bz++)
        {
            for (bx = minX; bx <= maxX; bx++)
            {
                blockID = world.GetBlock(bx, by, bz);

                if (!Block::IsSolid(blockID))
                    continue;

                blockMinX = (float)bx;
                blockMaxX = (float)bx + 1.0f;

                blockMinY = (float)by;
                blockMaxY = (float)by + 1.0f;

                blockMinZ = (float)bz;
                blockMaxZ = (float)bz + 1.0f;

                if (Block::IsSlab(blockID))
                {
                    orientation =
                        world.GetOrientation(bx, by, bz);

                    if (orientation >= 6)
                        continue;

                    switch (orientation)
                    {
                        case 1:
                            blockMinY = (float)by + 0.5f;
                            break;

                        case 2:
                            blockMaxX = (float)bx + 0.5f;
                            break;

                        case 3:
                            blockMinX = (float)bx + 0.5f;
                            break;

                        case 4:
                            blockMaxZ = (float)bz + 0.5f;
                            break;

                        case 5:
                            blockMinZ = (float)bz + 0.5f;
                            break;
                        case 6:
                            blockMinX = (float)bx + 0.25f;
                            blockMaxX = (float)bx + 0.75f;
                            break;

                        case 7:
                            blockMinZ = (float)bz + 0.25f;
                            blockMaxZ = (float)bz + 0.75f;
                            break;
                        default:
                            blockMaxY = (float)by + 0.5f;
                            break;
                    }
                }

                /*
                    Comprobar solapamiento horizontal.
                */
                if (x + PLAYER_RADIUS <= blockMinX + COLLISION_EPSILON ||
                    x - PLAYER_RADIUS >= blockMaxX - COLLISION_EPSILON ||
                    z + PLAYER_RADIUS <= blockMinZ + COLLISION_EPSILON ||
                    z - PLAYER_RADIUS >= blockMaxZ - COLLISION_EPSILON)
                    continue;

                /*
                    Calcular altura desde los pies.
                */
                stepHeight = blockMaxY - feetY;

                if (stepHeight <= COLLISION_EPSILON ||
                    stepHeight > 0.5f + COLLISION_EPSILON)
                    continue;

                if (stepHeight <= bestStep)
                    continue;

                candidateY = y + stepHeight;

                /*
                    Comprobar que el cuerpo tenga espacio.
                */
                if (!Check(world, x, candidateY, z))
                {
                    bestStep = stepHeight;
                    targetY = candidateY;
                }
            }
        }
    }

    if (bestStep > 0.0f)
    {
        y = targetY;
        return 1;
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
	{
    	x = newPosition;
	}
	else if (moveY <= 0.0f &&
    	     Check(world, x, y - 0.02f, z) &&
    	     TryStep(world, newPosition, y, z))
	{
    	x = newPosition;
	}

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
    {
        z = newPosition;
    }
    else if (moveY <= 0.0f &&
             Check(world, x, y - 0.02f, z) &&
             TryStep(world, x, y, newPosition))
    {
        z = newPosition;
    }

    	return landed;
}
