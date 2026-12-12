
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
	    STONEL = 10,
	    DIRT = 11,
	    ARCOIRIS = 12,
	    BAZUL = 13,
	    BCELESTE = 14,
	    BNEGRO = 15,
	    BCYAN = 16,
	    BGRIS1 = 17,
	    BGRIS2 = 18,
	    BVERDE = 19,
	    BLIMA = 20,
	    BMAGENTA = 21,
	    BNARANJA = 22,
	    BROSA = 23,
	    BPURPURA = 24,
	    BROJO = 25,
	    BMARRON = 26,
	    BBLANCO = 27,
	    BAMARILLO = 28,
	    LEAVESMARRON = 29,
	    LEAVESROJO = 30,
	    LEAVESAMARILLO = 31,
	    SOLU = 32,
	    STONEBLOCK = 33,
	    STONELISA = 34,
	    TABLANEGRA = 35,
	    TABLA = 36,
	    TABLABLANCA = 37,
	    WOODNEGRO = 38,
	    WOODBLANCA = 39,
		SLABSTONE = 40,
		SLABSTONEK = 41,
		SLABBRICK = 42,
		SLABGRASS = 43,
		LAZUL = 44,
	    LCELESTE = 45,
	    LNEGRO = 46,
	    LCYAN = 47,
	    LGRIS1 = 48,
	    LGRIS2 = 49,
	    LVERDE = 50,
	    LLIMA = 51,
	    LMAGENTA = 52,
	    LNARANJA = 53,
	    LROSA = 54,
	    LPURPURA = 55,
	    LROJO = 56,
	    LMARRON = 57,
	    LBLANCO = 58,
	    LAMARILLO = 59,
		LWOODNEGRO = 60,
		LWOODBLANCA = 61,
		LWOOD = 62,
		LTABLANEGRA = 63,
		LTABLABLANCA = 64,
		LTABLA = 65,
		LEAVESROSA = 66,
		SLABGLASS = 67,
		AIR_SOLID = 68
	};

    static int IsSolid(int blockID);
	static int IsValid(int blockID);
    static int IsSlab(int blockID);

    static int GetTextureID(int blockID);

    static int GetAvailableCount();
    static int GetAvailableID(int index);
    static const char *GetName(int blockID);
};

#endif

