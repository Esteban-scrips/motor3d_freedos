
#include "WorldFile.h"
#include "Block.h"

#include <stdio.h>
#include <string.h>

static int IsValidBlockID(int blockID)
{
    int i;

    if (blockID == Block::EMPTY)
        return 1;

    for (i = 0; i < Block::GetAvailableCount(); i++)
    {
        if (Block::GetAvailableID(i) == blockID)
            return 1;
    }

    return 0;
}

int SaveWorld(
    const char *filename,
    const char *worldName,
    const BlockWorld &world,
    float spawnX,
    float spawnY,
    float spawnZ,
    const int hotbar[9],
	int creativeMode
)
{
    FILE *file;
    int x, y, z;
    int blockID;
    int i;
	int orientation;
    if (!world.IsValid() || !filename || !worldName || !hotbar)
        return 0;

    file = fopen(filename, "wt");

    if (!file)
        return 0;

    fprintf(file, "MOTOR3D_WORLD\n");
    fprintf(file, "NAME %s\n", worldName);

    fprintf(file, "SIZE %d %d %d\n",
        world.GetWidth(),
        world.GetHeight(),
        world.GetDepth());

    fprintf(file, "SPAWN %.2f %.2f %.2f\n",
        spawnX, spawnY, spawnZ);

    fprintf(file, "HOTBAR");

    for (i = 0; i < 9; i++)
    {
        if (!IsValidBlockID(hotbar[i]))
        {
            fclose(file);
            return 0;
        }

        fprintf(file, " %d", hotbar[i]);
    }
	fprintf(file, "\nFLY %d\n", creativeMode ? 1 : 0);
    fprintf(file, "\nBLOCKS\n");

    for (y = 0; y < world.GetHeight(); y++)
    {
        for (z = 0; z < world.GetDepth(); z++)
        {
            for (x = 0; x < world.GetWidth(); x++)
            {
                blockID = world.GetBlock(x, y, z);

				if (blockID != Block::EMPTY)
				{
				    orientation = world.GetOrientation(x, y, z);

				    fprintf(file, "%d %d %d %d %d\n",
				        x, y, z, blockID, orientation);
				}
            }
        }
    }

    if (fclose(file) != 0)
        return 0;

    return 1;
}

int LoadWorld(
    const char *filename,
    char *worldName,
    int nameSize,
    BlockWorld &world,
    float &spawnX,
    float &spawnY,
    float &spawnZ,
    int hotbar[9],
	int &creativeMode
)
{
    FILE *file;
    char token[32];
    char loadedName[64];
	
    int width, height, depth;
	int x, y, z, blockID;
	int orientation;
    int loadedHotbar[9];
    int i;
    int result;
	int loadedCreativeMode;
    if (!filename || !worldName || nameSize <= 0 || !hotbar)
        return 0;

    file = fopen(filename, "rt");

    if (!file)
        return 0;

    if (fscanf(file, "%31s", token) != 1 ||
        strcmp(token, "MOTOR3D_WORLD") != 0)
        goto error;

    if (fscanf(file, "%31s %63s", token, loadedName) != 2 ||
        strcmp(token, "NAME") != 0)
        goto error;

    if ((int)strlen(loadedName) >= nameSize)
        goto error;

    if (fscanf(file, "%31s %d %d %d",
        token, &width, &height, &depth) != 4 ||
        strcmp(token, "SIZE") != 0)
        goto error;

    if (width <= 0 || height <= 0 || depth <= 0 ||
        width > 128 || height > 128 || depth > 128 ||
        (unsigned long)width * height * depth > 1000000UL)
        goto error;

    if (fscanf(file, "%31s %f %f %f",
        token, &spawnX, &spawnY, &spawnZ) != 4 ||
        strcmp(token, "SPAWN") != 0)
        {
            goto error;
        }
        else
        {
            spawnY += 0.5f;
        }

    if (fscanf(file, "%31s", token) != 1 ||
        strcmp(token, "HOTBAR") != 0)
        goto error;
	
    for (i = 0; i < 9; i++)
    {
        if (fscanf(file, "%d", &loadedHotbar[i]) != 1)
            goto error;

        if (!IsValidBlockID(loadedHotbar[i]))
            goto error;
    }
	if (fscanf(file, "%31s %d", token, &loadedCreativeMode) != 2 ||
    	strcmp(token, "FLY") != 0 ||
    	(loadedCreativeMode != 0 && loadedCreativeMode != 1))
    	goto error;
    
	if (fscanf(file, "%31s", token) != 1 ||
        strcmp(token, "BLOCKS") != 0)
        goto error;

    if (!world.Resize(width, height, depth))
        goto error;

    while (1)
	{
    	result = fscanf(file, "%d %d %d %d %d",
    	    &x, &y, &z, &blockID, &orientation);
	
    	if (result == EOF)
    	    break;
	
    	if (result != 5)
    	    goto error;

    	if (blockID == Block::EMPTY ||
    	    !IsValidBlockID(blockID))
    	    goto error;

    	if (orientation < 0 || orientation > 7)
    	    goto error;

    	if (!Block::IsSlab(blockID) &&
	        orientation > 3)
    	    goto error;

    	if (!world.SetBlock(x, y, z, blockID))
    	    goto error;

    	if (!world.SetOrientation(x, y, z, orientation))
    	    goto error;
	}
	creativeMode = loadedCreativeMode;
    strcpy(worldName, loadedName);

    for (i = 0; i < 9; i++)
        hotbar[i] = loadedHotbar[i];

    fclose(file);
    return 1;

error:

    fclose(file);
    return 0;
}

