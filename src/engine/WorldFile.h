
#ifndef WORLDFILE_H
#define WORLDFILE_H

#include "BlockWorld.h"

int SaveWorld(
    const char *filename,
    const char *worldName,
    const BlockWorld &world,
    float spawnX,
    float spawnY,
    float spawnZ,
    const int hotbar[9],
    int creativeMode
);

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
);

#endif

