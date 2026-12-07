
#ifndef BLOCK_H
#define BLOCK_H

class Block
{
public:
    enum Type
    {
        EMPTY = 0,

        GRASS = 1,
        GLASS = 2,
        LEAVES = 3,
        REGRBL = 4,
        STONEK = 5,
        STONE = 6,
        WOOD = 7,
        WIREFRAME = 8,
		BRICK = 9,
		STONEL = 10
    };

    static int IsSolid(int blockID);
    static int GetTextureID(int blockID);

    static int GetAvailableCount();
    static int GetAvailableID(int index);
    static const char *GetName(int blockID);
};

#endif

