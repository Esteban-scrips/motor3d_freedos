
#ifndef BLOCKWORLD_H
#define BLOCKWORLD_H

#include "Block.h"
#include "Model.h"

class BlockWorld
{
private:
    int width;
    int height;
    int depth;

    unsigned char *blocks;
    unsigned char *orientations;

    int GetIndex(int x, int y, int z) const;

public:
    BlockWorld(int w, int h, int d);
    ~BlockWorld();

    int IsInside(int x, int y, int z) const;
    int IsValid() const;

    int GetWidth() const;
    int GetHeight() const;
    int GetDepth() const;

    int Resize(int w, int h, int d);
    void Clear();

    int SetBlock(int x, int y, int z, int blockID);
    int GetBlock(int x, int y, int z) const;

    int SetOrientation(
        int x, int y, int z, int orientation
    );

    int GetOrientation(
        int x, int y, int z
    ) const;

    int BuildMesh(
        Model &model,
        const Model *slabModel = 0
    ) const;
};

#endif

