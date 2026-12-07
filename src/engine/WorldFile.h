#ifndef WORLDFILE_H
#define WORLDFILE_H

#include "BlockWorld.h"

int SaveWorld(
    const char *filename,
    const char *worldName,
    const BlockWorld &world,
    float spawnX,
    float spawnY,
    float spawnZ
);

int LoadWorld(
    const char *filename,
    char *worldName,
    int nameSize,
    BlockWorld &world,
    float &spawnX,
    float &spawnY,
    float &spawnZ
);

#endif
