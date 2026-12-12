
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
	{ Block::STONEL, 32, "STONEL" },
	{ Block::DIRT, 26, "DIRT" },
	{ Block::ARCOIRIS, 7, "ARCOIRIS" },

	{ Block::BAZUL, 8, "BAZUL" },
	{ Block::BCELESTE, 9, "BCELESTE" },
	{ Block::BNEGRO, 10, "BNEGRO" },
	{ Block::BCYAN, 11, "BCYAN" },
	{ Block::BGRIS1, 12, "BGRIS1" },
	{ Block::BGRIS2, 13, "BGRIS2" },
	{ Block::BVERDE, 15, "BVERDE" },
	{ Block::BLIMA, 14, "BLIMA" },
	{ Block::BMAGENTA, 16, "BMAGENTA" },
	{ Block::BNARANJA, 17, "BNARANJA" },
	{ Block::BROSA, 18, "BROSA" },
	{ Block::BPURPURA, 19, "BPURPURA" },
	{ Block::BROJO, 20, "BROJO" },
	{ Block::BMARRON, 21, "BMARRON" },
	{ Block::BBLANCO, 22, "BBLANCO" },
	{ Block::BAMARILLO, 23, "BAMARILLO" },

	{ Block::LEAVESMARRON, 27, "LEAVESMARRON" },
	{ Block::LEAVESROJO, 28, "LEAVESROJO" },
	{ Block::LEAVESAMARILLO, 29, "LEAVESAMARILLO" },
	{ Block::SOLU, 30, "SOLU" },
	{ Block::STONEBLOCK, 31, "STONEBLOCK" },
	{ Block::STONELISA, 32, "STONELISA" },
	{ Block::TABLANEGRA, 33, "TABLANEGRA" },
	{ Block::TABLA, 34, "TABLA" },
	{ Block::TABLABLANCA, 35, "TABLABLANCA" },
	{ Block::WOODNEGRO, 36, "WOODNEGRO" },
	{ Block::WOODBLANCA, 37, "WOODBLANCA" },
	{ Block::SLABSTONE, 43, "SLABSTONE" },
	{ Block::SLABSTONEK,  44,  "SLABSTONEK"  },
	{ Block::SLABBRICK, 42,  "SLABBRICK" },
	{ Block::SLABGRASS,  41, "SLABGRASS"  },
	
	{ Block::LAZUL,  45, "LAZUL"  },
	{ Block::LCELESTE,  46, "LCELESTE"  },
	{ Block::LNEGRO,  47, "LNEGRO"  },
	{ Block::LCYAN,  49, "LCYAN"  },
	{ Block::LGRIS1,  50, "LGRIS1"  },
	{ Block::LGRIS2,  51, "LGRIS2"  },
	{ Block::LVERDE,  53, "LVERDE"  },
	{ Block::LLIMA,  52, "LLIMA"  },
	{ Block::LMAGENTA,  54, "LMAGENTA"  },
	{ Block::LNARANJA,  55, "LNARANJA"  },
	{ Block::LROSA,  56, "LROSA"  },
	{ Block::LPURPURA, 57, "LPURPURA" },
	{ Block::LROJO, 58, "LROJO" },
	{ Block::LMARRON,  48, "LMARRON"  },
	{ Block::LBLANCO,  59, "LBLANCO"  },
	{ Block::LAMARILLO,  60, "LAMARILLO"  },

	{ Block::LWOODNEGRO,  64, "LWOODNEGRO"  },
	{ Block::LWOODBLANCA,  66, "LWOODBLANCA"  },
	{ Block::LWOOD,  65, "LWOOD"  },
	{ Block::LTABLANEGRA,  69, "LTABLANEGRA"  },
	{ Block::LTABLABLANCA,  68, "LTABLABLANCA"  },
	{ Block::LTABLA,  67, "LTABLA"  },
	{ Block::LEAVESROSA,  70, "LEAVESROSA"  },
	{ Block::SLABGLASS, 71, "SLABGLASS" },
	{ Block::AIR_SOLID, 0, "AIR_SOLID" },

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
int Block::IsValid(int blockID)
{
    int i;

    if (blockID == EMPTY)
        return 1;

    for (i = 0; i < availableBlockCount; i++)
    {
        if (availableBlocks[i].id == blockID)
            return 1;
    }

    return 0;
}


int Block::IsSlab(int blockID)
{
    switch (blockID)
    {
        case SLABSTONE:
        case SLABSTONEK:
        case SLABBRICK:
        case SLABGRASS:
		case LAZUL:
	    case LCELESTE:
	    case LNEGRO:
	    case LCYAN:
	    case LGRIS1:
	    case LGRIS2:
	    case LVERDE:
	    case LLIMA:
	    case LMAGENTA:
	    case LNARANJA:
	    case LROSA:
	    case LPURPURA:
	    case LROJO:
	    case LMARRON:
	    case LBLANCO:
	    case LAMARILLO:
		case LWOODNEGRO:
		case LWOODBLANCA:
		case LWOOD:
		case LTABLANEGRA:
		case LTABLABLANCA:
		case LTABLA:
		case SLABGLASS:

            return 1;
    }

    return 0;
}
