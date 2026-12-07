
#include "WorldFile.h"
#include <stdio.h>
#include <string.h>

int SaveWorld(
    const char *filename,
    const char *worldName,
    const BlockWorld &world,
    float spawnX,
    float spawnY,
    float spawnZ
)
{
    FILE *file;
    int x, y, z;
    int blockID;

    if (!world.IsValid() || !filename || !worldName)
        return 0;

    file = fopen(filename, "wt");

    if (!file)
        return 0;

    fprintf(file, "MOTOR3D_WORLD\n");
    fprintf(file, "VERSION 1\n");
    fprintf(file, "NAME %s\n", worldName);

    fprintf(file, "SIZE %d %d %d\n",
        world.GetWidth(),
        world.GetHeight(),
        world.GetDepth());

    fprintf(file, "SPAWN %.2f %.2f %.2f\n",
        spawnX, spawnY, spawnZ);

    fprintf(file, "BLOCKS\n");

    for (y = 0; y < world.GetHeight(); y++)
    {
        for (z = 0; z < world.GetDepth(); z++)
        {
            for (x = 0; x < world.GetWidth(); x++)
            {
                blockID = world.GetBlock(x, y, z);

                if (blockID != Block::EMPTY)
                {
                    fprintf(file, "%d %d %d %d\n",
                        x, y, z, blockID);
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
    float &spawnZ
)
{
    FILE *file;
    char token[32];
    char loadedName[64];

    int version;
    int width, height, depth;
    int x, y, z, blockID;
    int result;

    if (!filename || !worldName || nameSize <= 0)
        return 0;

    file = fopen(filename, "rt");

    if (!file)
        return 0;

    if (fscanf(file, "%31s", token) != 1 ||
        strcmp(token, "MOTOR3D_WORLD") != 0)
        goto error;

    if (fscanf(file, "%31s %d", token, &version) != 2 ||
        strcmp(token, "VERSION") != 0 ||
        version != 1)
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
        goto error;

    if (fscanf(file, "%31s", token) != 1 ||
        strcmp(token, "BLOCKS") != 0)
        goto error;

    if (!world.Resize(width, height, depth))
        goto error;

    strcpy(worldName, loadedName);

    while (1)
    {
        result = fscanf(file, "%d %d %d %d",
            &x, &y, &z, &blockID);

        if (result == EOF)
            break;

        if (result != 4)
            goto error;

        if (!world.SetBlock(x, y, z, blockID))
            goto error;
    }

    fclose(file);
    return 1;

error:

    fclose(file);
    return 0;
}

