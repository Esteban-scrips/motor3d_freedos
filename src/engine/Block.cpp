
#include "Block.h"

/*
    Registro de bloques disponibles.
    Para agregar un bloque nuevo, incorporar una entrada
    con su ID, textura y nombre.
*/

struct BlockInfo
{
    int id;
    int textureID;
    const char *name;
};

static const BlockInfo availableBlocks[] =
{
    { Block::GRASS,  0, "GRASS"  },
    { Block::GLASS,  1, "GLASS"  },
    { Block::LEAVES, 2, "LEAVES" },
    { Block::REGRBL, 3, "REGRBL" },
    { Block::STONEK, 4, "STONEK" },
    { Block::STONE,  5, "STONE"  },
    { Block::WOOD,   6, "WOOD"   },
	{ Block::WIREFRAME, 38, "WIREFRAME" },
	{ Block::BRICK, 24, "BRICK" },
	{ Block::STONEL, 32, "STONEL" }
};

static const int availableBlockCount =
    sizeof(availableBlocks) / sizeof(availableBlocks[0]);

int Block::GetAvailableCount()
{
    return availableBlockCount;
}

int Block::GetAvailableID(int index)
{
    if (index < 0 || index >= availableBlockCount)
        return EMPTY;

    return availableBlocks[index].id;
}

const char *Block::GetName(int blockID)
{
    int i;

    for (i = 0; i < availableBlockCount; i++)
    {
        if (availableBlocks[i].id == blockID)
            return availableBlocks[i].name;
    }

    return "EMPTY";
}

int Block::IsSolid(int blockID)
{
    int i;

    for (i = 0; i < availableBlockCount; i++)
    {
        if (availableBlocks[i].id == blockID)
            return 1;
    }

    return 0;
}

int Block::GetTextureID(int blockID)
{
    int i;

    for (i = 0; i < availableBlockCount; i++)
    {
        if (availableBlocks[i].id == blockID)
            return availableBlocks[i].textureID;
    }

    return -1;
}

