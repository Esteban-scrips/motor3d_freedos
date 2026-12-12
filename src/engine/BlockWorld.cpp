
#include "BlockWorld.h"
#include "Vector.h"
#include <stdlib.h>
#include <math.h>

BlockWorld::BlockWorld(int w, int h, int d)
{
    unsigned long count;

    width = w;
    height = h;
    depth = d;

    blocks = 0;
    orientations = 0;

    if (w <= 0 || h <= 0 || d <= 0)
        return;

    count = (unsigned long)w * h * d;

    blocks = (unsigned char *)malloc(count);
    orientations = (unsigned char *)malloc(count);

    if (!blocks || !orientations)
    {
        if (blocks)
            free(blocks);

        if (orientations)
            free(orientations);

        blocks = 0;
        orientations = 0;
        return;
    }

    Clear();
}


int BlockWorld::IsInside(int x, int y, int z) const
{
    return x >= 0 && x < width &&
           y >= 0 && y < height &&
           z >= 0 && z < depth;
}


BlockWorld::~BlockWorld()
{
    if (blocks)
        free(blocks);

    if (orientations)
        free(orientations);
}


int BlockWorld::IsValid() const
{
    return blocks != 0 && orientations != 0;
}

int BlockWorld::GetWidth() const
{
    return width;
}

int BlockWorld::GetHeight() const
{
    return height;
}

int BlockWorld::GetDepth() const
{
    return depth;
}


int BlockWorld::Resize(int w, int h, int d)
{
    unsigned char *newBlocks;
    unsigned char *newOrientations;
    unsigned long count;

    if (w <= 0 || h <= 0 || d <= 0)
        return 0;

    count = (unsigned long)w * h * d;

    newBlocks = (unsigned char *)malloc(count);
    newOrientations = (unsigned char *)malloc(count);

    if (!newBlocks || !newOrientations)
    {
        if (newBlocks)
            free(newBlocks);

        if (newOrientations)
            free(newOrientations);

        return 0;
    }

    if (blocks)
        free(blocks);

    if (orientations)
        free(orientations);

    width = w;
    height = h;
    depth = d;

    blocks = newBlocks;
    orientations = newOrientations;

    Clear();

    return 1;
}

int BlockWorld::GetIndex(int x, int y, int z) const
{
    return x + z * width + y * width * depth;
}

void BlockWorld::Clear()
{
    unsigned long count;
    unsigned long i;

    if (!blocks || !orientations)
        return;

    count = (unsigned long)width * height * depth;

    for (i = 0; i < count; i++)
    {
        blocks[i] = Block::EMPTY;
        orientations[i] = 0;
    }
}


int BlockWorld::SetBlock(
    int x, int y, int z, int blockID)
{
    if (!blocks)
        return 0;

    if (x < 0 || x >= width ||
        y < 0 || y >= height ||
        z < 0 || z >= depth)
        return 0;

	if (!Block::IsValid(blockID))
        return 0;

    blocks[GetIndex(x, y, z)] =
        (unsigned char)blockID;
	orientations[GetIndex(x, y, z)] = 0;
    return 1;
}

int BlockWorld::GetBlock(int x, int y, int z) const
{
    if (!blocks)
        return Block::EMPTY;

    if (x < 0 || x >= width ||
        y < 0 || y >= height ||
        z < 0 || z >= depth)
        return Block::EMPTY;

    return blocks[GetIndex(x, y, z)];

}

int BlockWorld::SetOrientation(
    int x,
    int y,
    int z,
    int orientation
)
{
    int blockID;
    int index;

    if (!blocks || !orientations)
        return 0;

    if (!IsInside(x, y, z))
        return 0;

    blockID = GetBlock(x, y, z);

    if (blockID == Block::EMPTY)
        return 0;

    if (Block::IsSlab(blockID))
    {
        if (orientation < 0 || orientation > 7)
            return 0;
    }
    else
    {
        if (orientation < 0 || orientation > 3)
            return 0;
    }

    index = GetIndex(x, y, z);

    orientations[index] = (unsigned char)orientation;

    return 1;
}

int BlockWorld::GetOrientation(
    int x,
    int y,
    int z
) const
{
    if (!orientations)
        return 0;

    if (!IsInside(x, y, z))
        return 0;

    return orientations[GetIndex(x, y, z)];
}

int BlockWorld::BuildMesh(
    Model &model,
    const Model *slabModel
) const
{
	static const int orientationFaceMap[4][6] =
{
    /* Caras mundiales: Z- Z+ X- X+ Y+ Y- */

    { 0, 1, 2, 3, 4, 5 }, /* 0: Normal */
    { 4, 5, 2, 3, 1, 0 }, /* 1: 90 grados en X */
    { 0, 1, 5, 4, 2, 3 }, /* 2: 90 grados en Z */
    { 1, 0, 2, 3, 5, 4 }  /* 3: 180 grados en X */
};

    static const int faceVertices[6][4] =
    {
        {0, 3, 2, 1},
        {4, 5, 6, 7},
        {0, 4, 7, 3},
        {1, 2, 6, 5},
        {3, 7, 6, 2},
        {0, 1, 5, 4}
    };

    static const int neighborOffset[6][3] =
    {
        { 0,  0, -1},// Z- frontal
        { 0,  0,  1},// Z+ trasera
        {-1,  0,  0},// X- izquierda
        { 1,  0,  0},// X+ derecha
        { 0,  1,  0},// Y+ superior
        { 0, -1,  0}// Y- inferior
    };
	static const int blockFaceTexture[68][6] =
	{	
    	// Z-  Z+  X-  X+  Y+  Y-
    	{  0,  0,  0,  0,  0,  0 }, // EMPTY
    	{  25,  25,  25,  25,  0,  26 }, // GRASS
    	{  1,  1,  1,  1,  1,  1 }, // GLASS
    	{  2,  2,  2,  2,  2,  2 }, // LEAVES
    	{  3,  3,  3,  3,  3,  3 }, // REGRBL
    	{  4,  4,  4,  4,  4,  4 }, // STONEK
    	{  5,  5,  5,  5,  5,  5 }, // STONE
    	{  6,  6,  6,  6,  62,  62 }, // WOOD
    	{  0,  0,  0,  0,  0,  0 },  // WIREFRAME
		{ 24, 24, 24, 24, 24, 24 },  // BRICK
		{ 32, 32, 32, 32, 32, 32 },  // STONEL
		{ 26, 26, 26, 26, 26, 26 },  // DIRT
		{ 7, 7, 7, 7, 39, 40 },  // ARCOIRIS
		{ 8, 8, 8, 8, 8, 8 },  // BAZUL
		{ 9, 9, 9, 9, 9, 9 },  // BCELESTE
		{ 10, 10, 10, 10, 10, 10 },  // BNEGRO
		{ 11, 11, 11, 11, 11, 11 },  // BCYAN
		{ 12, 12, 12, 12, 12, 12 },  // BGRIS1
		{ 13, 13, 13, 13, 13, 13 },  // BGRIS2
		{ 15, 15, 15, 15, 15, 15 },  // BVERDE
		{ 14, 14, 14, 14, 14, 14 },  // BLIMA
		{ 16, 16, 16, 16, 16, 16 },  // BMAGENTA
		{ 17, 17, 17, 17, 17, 17 },  // BNARANJA
		{ 18, 18, 18, 18, 18, 18 },  // BROSA
		{ 19, 19, 19, 19, 19, 19 },  // BPURPURA
		{ 20, 20, 20, 20, 20, 20 },  // BROJO
		{ 21, 21, 21, 21, 21, 21 },  // BMARRON
		{ 22, 22, 22, 22, 22, 22 },  // BBLANCO
		{ 23, 23, 23, 23, 23, 23 },  // BAMARILLO
		{ 27, 27, 27, 27, 27, 27 }, // LEAVESMARRON
		{ 28, 28, 28, 28, 28, 28 },  // LEAVESROJO
		{ 29, 29, 29, 29, 29, 29 },  // LEAVESAMARILLO
		{ 30, 30, 30, 30, 30, 30 },  // SOLU
		{ 31, 31, 31, 31, 31, 31 },  // STONEBLOCK
		{ 32, 32, 32, 32, 32, 32 },  // STONELISA
		{ 33, 33, 33, 33, 33, 33 },  // TABLANEGRA
		{ 34, 34, 34, 34, 34, 34 },  // TABLA
		{ 35, 35, 35, 35, 35, 35 },  // TABLABLANCA
		{ 36, 36, 36, 36, 61, 61 },  // WOODNEGRO
		{ 37, 37, 37, 37, 63, 63 },  // WOODBLANCA
		{ 43, 43, 43, 43, 5, 5 }, // SLABSTONE 40
        { 44, 44, 44, 44, 4, 4 }, // SLABSTONEK 41
        {42,42,42,42,24,24}, // SLABBRICK 42
        {41,41,41,41,0,26},  // SLABGRASS 43
		{ 46, 46, 46, 46, 8, 8 },  // LAZUL
		{ 45, 45, 45, 45, 9, 9 },  // LCELESTE
		{ 47, 47, 47, 47, 10, 10 },  // LNEGRO
		{ 49, 49, 49, 49, 11, 11 },  // LCYAN
		{ 50, 50, 50, 50, 12, 12 },  // LGRIS1
		{ 51, 51, 51, 51, 13, 13 },  // LGRIS2
		{ 53, 53, 53, 53, 15, 15 },  // LVERDE
		{ 52, 52, 52, 52, 14, 14 },  // LLIMA
		{ 54, 54, 54, 54, 16, 16 },  // LMAGENTA
		{ 55, 55, 55, 55, 17, 17 },  // LNARANJA
		{ 56, 56, 56, 56, 18, 18 },  // LROSA
		{ 57, 57, 57, 57, 19, 19 },  // LPURPURA
		{ 58, 58, 58, 58, 20, 20 },  // LROJO
		{ 48, 48, 48, 48, 21, 21 },  // LMARRON
		{ 59, 59, 59, 59, 22, 22 },  // LBLANCO
		{ 60, 60, 60, 60, 23, 23 },  // LAMARILLO
		{ 64, 64, 64, 64, 61, 61 }, // LWOODNEGRO
		{ 66, 66, 66, 66, 63, 63 },  // LWOODBLANCA
		{ 65, 65, 65, 65, 62, 62 },  // LWOOD
		{ 69, 69, 69, 69, 33, 33 },  // LTABLANEGRA
		{ 68, 68, 68, 68, 35, 35 },  // LTABLABLANCA
		{ 67, 67, 67, 67, 34, 34 },  // LTABLA
		{ 70, 70, 70, 70, 70, 70 },  // LEAVESROSA
		{ 71, 71, 71, 71, 1, 1 }, // SLABGLASS 67

	};
    static const int blockFaceRotation[68][6] =
	{
    	// Z-  Z+  X-  X+  Y+  Y-
    	{  0,  0,  0,  0,  0,  0 }, // EMPTY 1
    	{  1,  0,  1,  0,  0,  0 }, // GRASS 2
    	{  0,  0,  0,  0,  0,  0 }, // GLASS 3
    	{  1,  0,  1,  0,  0,  0 }, // LEAVES 4
    	{  0,  0,  0,  0,  0,  0 }, // REGRBL 5
    	{  0,  0,  0,  0,  0,  0 }, // STONEK 6
    	{  0,  0,  0,  0,  0,  0 }, // STONE 7
    	{  3,  0,  3,  0,  0,  0 }, // WOOD 8
    	{  0,  0,  0,  0,  0,  0 },  // WIREFRAME 9
		{  1,  0,  1,  0,  0,  0 }, // BRICK 10
		{  1,  0,  1,  0,  0,  0 }, // STONEL 11
		{  1,  0,  1,  0,  0,  0 }, // DIRT 12
		{  1,  1,  0,  0,  0,  0 }, // ARCOIRIS 13
		{  1,  0,  1,  0,  0,  0 }, // BAZUL 14
		{  1,  0,  1,  0,  0,  0 }, // BCELESTE 15
		{  1,  0,  1,  0,  0,  0 }, // BNEGRO 16
		{  1,  0,  1,  0,  0,  0 }, // BCYAN 17
		{  1,  0,  1,  0,  0,  0 }, // BGRIS1 18
		{  1,  0,  1,  0,  0,  0 }, // BGRIS2 19
		{  1,  0,  1,  0,  0,  0 }, // BVERDE 20
		{  1,  0,  1,  0,  0,  0 },  // BLIMA 21
		{  1,  0,  1,  0,  0,  0 },  // BMAGENTA 22
		{  1,  0,  1,  0,  0,  0 },  // BNARANJA 23
		{  1,  0,  1,  0,  0,  0 },  // BROSA 24
		{  1,  0,  1,  0,  0,  0 },  // BPURPURA 25
		{  1,  0,  1,  0,  0,  0 },  // BROJO 26
		{  1,  0,  1,  0,  0,  0 },  // BMARRON 27
		{  1,  0,  1,  0,  0,  0 }, // BBLANCO 28
		{  1,  0,  1,  0,  0,  0 },  // BAMARILLO 29
		{  1,  0,  1,  0,  0,  0 },  // LEAVESMARRON 27
		{  1,  0,  1,  0,  0,  0 },  // LEAVESROJO 28
		{  1,  0,  1,  0,  0,  0 },  // LEAVESAMARILLO 29
		{  1,  0,  1,  0,  0,  0 },  // SOLU 30
		{  1,  0,  3,  2,  0,  0 },  // STONEBLOCK 31
		{  1,  0,  1,  0,  0,  0 },  // STONELISA 32
		{  1,  0,  1,  0,  0,  0 },  // TABLANEGRA 33
		{  1,  0,  1,  0,  0,  0 },  // TABLA 34
		{  1,  0,  1,  0,  0,  0 },  // TABLABLANCA 35
		{  1,  0,  1,  0,  0,  0 },  // WOODNEGRO 36
		{  1,  0,  1,  0,  0,  0 },  // WOODBLANCA 37
        { 0, 0, 0, 0, 0, 0 }, // SLABSTONE 40
        { 0, 0, 0, 0, 0, 0 }, // SLABSTONEK 41
        { 0, 0, 0, 0, 0, 0 }, // SLABBRICK 42
        { 2, 2, 2, 2, 0, 0 },  // SLABGRASS 43
		{ 0, 0, 0, 0, 0, 0 },  // LAZUL 44
		{ 0, 0, 0, 0, 0, 0 },  // LCELESTE 45
		{ 0, 0, 0, 0, 0, 0 },  // LNEGRO 46
		{ 0, 0, 0, 0, 0, 0 },  // LCYAN 47
		{ 0, 0, 0, 0, 0, 0 },  // LGRIS1 48
		{ 0, 0, 0, 0, 0, 0 },  // LGRIS2 49
		{ 0, 0, 0, 0, 0, 0 },  // LVERDE 50
		{ 0, 0, 0, 0, 0, 0 },  // LLIMA 51
		{ 0, 0, 0, 0, 0, 0 },  // LMAGENTA 52
		{ 0, 0, 0, 0, 0, 0 },  // LNARANJA 53
		{ 0, 0, 0, 0, 0, 0 },  // LROSA 54
		{ 0, 0, 0, 0, 0, 0 },  // LPURPURA 55
		{ 0, 0, 0, 0, 0, 0 },  // LROJO 56
		{ 0, 0, 0, 0, 0, 0 },  // LMARRON 57
		{ 0, 0, 0, 0, 0, 0 },  // LBLANCO 58
		{ 0, 0, 0, 0, 0, 0 },  // LAMARILLO 59
    	{  0,  0,  0,  0,  0,  0 }, // LWOODNEGRO 60
    	{  0,  0,  0,  0,  0,  0 }, // LWOODBLANCA 61
    	{  0,  0,  0,  0,  0,  0 }, // LWOOD 62
    	{  0,  0,  0,  0,  0,  0 }, // LTABLANEGRA 63
    	{  0,  0,  0,  0,  0,  0 }, // LTABLABLANCA 64
    	{  0,  0,  0,  0,  0,  0 }, // LTABLA 65
    	{  1,  0,  1,  0,  0,  0 }, // LEAVESROSA 66
		{ 0, 0, 0, 0, 0, 0 }, // SLABGLASS 67
	};
	static const float faceUV[6][4][2] =
	{
    	// Cara frontal (Z-)
    	{
    		{1.0f, 1.0f},
		    {0.0f, 1.0f},
		    {0.0f, 0.0f},
		    {1.0f, 0.0f}
		},

	    // Cara trasera (Z+)
	    {
    	    {1.0f, 0.0f},
	        {0.0f, 0.0f},
	        {0.0f, 1.0f},
    	    {1.0f, 1.0f}
    	},
	
    	// Cara izquierda (X-)
    	{
		    {1.0f, 0.0f},
		    {1.0f, 1.0f},
		    {0.0f, 1.0f},
		    {0.0f, 0.0f}
		},
	
    	// Cara derecha (X+)
    	{
		    {0.0f, 0.0f},
		    {0.0f, 1.0f},
		    {1.0f, 1.0f},
		    {1.0f, 0.0f}
		},
	
    	// Cara superior (Y+)
    	{
    	    {0.0f, 0.0f},
    	    {0.0f, 1.0f},
    	    {1.0f, 1.0f},
    	    {1.0f, 0.0f}
    	},
	
    	// Cara inferior (Y-)
    	{
    	    {0.0f, 1.0f},
    	    {1.0f, 1.0f},
    	    {1.0f, 0.0f},
    	    {0.0f, 0.0f}
    	}
	};	

    int x, y, z;
    int face, i;
    int blockID;
	int rotation;
	int uvIndex;
	float u, v;
    int textureID;
    int vertexBase;
    int texBase;
	const Vector3 *slabVertices;
	const ModelTexCoord *slabTexCoords;
	const ModelTriangle *slabTriangles;

	int slabOrientation;
    float slabX, slabY, slabZ;

	int slabVertexCount;
	int slabTexCoordCount;
	int slabTriangleCount;

	int slabBaseVertex;
	int slabBaseTexCoord;
	int slabIndex;

	int slabTA;
	int slabTB;
	int slabTC;
	int slabFace;
    int slabTextureID;
	int slabFaceTextureID[6];
	int slabSideTextureID;
	int slabRotation;
    int slabUVIndex;
    float slabU[3];
    float slabV[3];
    const Vector3 *meshVertices;
    Vector3 slabNormal;
    Vector3 slabEdge1;
    Vector3 slabEdge2;
    float slabAbsX;
    float slabAbsY;
    float slabAbsZ;
    int a, b, c, d;
    int nx, ny, nz;
	int orientation;
	int sourceFace;
	int vertexIndex;

	float oldX;
	float oldY;
	float oldZ;
	
	int neighborID;
    Vector3 vertices[8];
	
    if (!blocks)
        return 0;

    model.Clear();

    for (y = 0; y < height; y++)
    {
        for (z = 0; z < depth; z++)
        {
            for (x = 0; x < width; x++)
            {
                blockID = GetBlock(x, y, z);
				/* AIR_SOLID colisiona, pero no genera geometria. */
				if (blockID == Block::AIR_SOLID)
    				continue;

                if (!Block::IsSolid(blockID) &&
    				blockID != Block::WIREFRAME)
    				continue;

				textureID = Block::GetTextureID(blockID);
				/*
				    SLAB:
				    Copia la geometría del modelo OBJ.
				    No genera el cubo normal.
				*/

				if (Block::IsSlab(blockID))
				{
				    if (slabModel == 0)
				        return 0;

				    slabVertexCount = slabModel->GetVertexCount();
				    slabTexCoordCount = slabModel->GetTexCoordCount();
				    slabTriangleCount = slabModel->GetTriangleCount();

				    if (slabVertexCount <= 0 || slabTriangleCount <= 0)
				        return 0;

				    slabVertices = slabModel->GetVertices();
				    slabTexCoords = slabModel->GetTexCoords();
				    slabTriangles = slabModel->GetTriangles();

				    if (slabVertices == 0 || slabTriangles == 0)
				        return 0;

				    if (slabTexCoordCount > 0 && slabTexCoords == 0)
				        return 0;

				    slabBaseVertex = model.GetVertexCount();
				    slabBaseTexCoord = model.GetTexCoordCount();

				    /* Obtener orientación individual de la losa */

				    slabOrientation = GetOrientation(x, y, z);

				    /* Inicializar las seis texturas */

				    for (i = 0; i < 6; i++)
				    {
				        slabFaceTextureID[i] = blockFaceTexture[blockID][i];
				    }

				    /* Obtener textura lateral */

				    switch (blockID)
				    {
				        case Block::SLABGRASS:
				            slabSideTextureID = 41;
				            break;

				        case Block::SLABBRICK:
				            slabSideTextureID = 42;
				            break;

				        case Block::SLABSTONE:
				            slabSideTextureID = 43;
				            break;

				        case Block::SLABSTONEK:
				            slabSideTextureID = 44;
				            break;

				        case Block::LAZUL:
				            slabSideTextureID = 45;
				            break;

				        case Block::LCELESTE:
				            slabSideTextureID = 46;
				            break;

				        case Block::LNEGRO:
				            slabSideTextureID = 47;
				            break;

				        case Block::LCYAN:
				            slabSideTextureID = 49;
				            break;

				        case Block::LGRIS1:
				            slabSideTextureID = 50;
				            break;

				        case Block::LGRIS2:
				            slabSideTextureID = 51;
				            break;

				        case Block::LVERDE:
				            slabSideTextureID = 53;
				            break;

				        case Block::LLIMA:
				            slabSideTextureID = 52;
				            break;

				        case Block::LMAGENTA:
				            slabSideTextureID = 54;
				            break;

				        case Block::LNARANJA:
				            slabSideTextureID = 55;
				            break;

				        case Block::LROSA:
				            slabSideTextureID = 56;
				            break;

				        case Block::LPURPURA:
				            slabSideTextureID = 57;
				            break;

				        case Block::LROJO:
				            slabSideTextureID = 58;
				            break;

				        case Block::LMARRON:
				            slabSideTextureID = 48;
				            break;

				        case Block::LBLANCO:
				            slabSideTextureID = 59;
				            break;

				        case Block::LAMARILLO:
				            slabSideTextureID = 60;
				            break;

				        case Block::LWOODNEGRO:
				            slabSideTextureID = 64;
				            break;

				        case Block::LWOODBLANCA:
				            slabSideTextureID = 66;
				            break;

				        case Block::LWOOD:
				            slabSideTextureID = 65;
				            break;

				        case Block::LTABLANEGRA:
				            slabSideTextureID = 69;
				            break;

				        case Block::LTABLABLANCA:
				            slabSideTextureID = 68;
				            break;

				        case Block::LTABLA:
				            slabSideTextureID = 67;
				            break;

						default:
				            slabSideTextureID = textureID;
				            break;
				    }

				    /* Aplicar texturas según orientación */

				    switch (slabOrientation)
				    {
				        case 0:
				            /* Parte maciza abajo */

				            for (i = 0; i <= 3; i++)
				                slabFaceTextureID[i] = slabSideTextureID;

				            break;

				        case 1:
				            /* Parte maciza arriba */

				            for (i = 0; i <= 3; i++)
				                slabFaceTextureID[i] = slabSideTextureID;

				            slabFaceTextureID[4] = blockFaceTexture[blockID][5];
				            slabFaceTextureID[5] = blockFaceTexture[blockID][4];

				            break;

				        case 2:
				        case 3:
				            /* Parte maciza hacia X */

				            slabFaceTextureID[0] = slabSideTextureID;
				            slabFaceTextureID[1] = slabSideTextureID;
				            slabFaceTextureID[4] = slabSideTextureID;
				            slabFaceTextureID[5] = slabSideTextureID;


				            
				                if (slabOrientation == 2)
				                {
				                    slabFaceTextureID[2] = blockFaceTexture[blockID][5];
        				            slabFaceTextureID[3] = blockFaceTexture[blockID][4];
				                }
				                else
				                {
				                    slabFaceTextureID[2] = blockFaceTexture[blockID][4];
        							slabFaceTextureID[3] = blockFaceTexture[blockID][5];
    
				                }
				            

				            break;

				        case 4:
				        case 5:
				            /* Parte maciza hacia Z */
				
				            slabFaceTextureID[2] = slabSideTextureID;
				            slabFaceTextureID[3] = slabSideTextureID;
				            slabFaceTextureID[4] = slabSideTextureID;
				            slabFaceTextureID[5] = slabSideTextureID;


				            
				                if (slabOrientation == 4)
				                {
				                    slabFaceTextureID[0] = blockFaceTexture[blockID][5];
				                    slabFaceTextureID[1] = blockFaceTexture[blockID][4];
 
				                }
				                else
				                {
				                    slabFaceTextureID[0] = blockFaceTexture[blockID][4];
				                    slabFaceTextureID[1] = blockFaceTexture[blockID][5];
  
				                }
				            

				            break;
				        
				        case 6:
				            /* Placa vertical centrada en X */

            				slabFaceTextureID[0] = slabSideTextureID;
					        slabFaceTextureID[1] = slabSideTextureID;
            				slabFaceTextureID[4] = slabSideTextureID;
				            slabFaceTextureID[5] = slabSideTextureID;

				            slabFaceTextureID[2] = 				blockFaceTexture[blockID][4];
				            slabFaceTextureID[3] = blockFaceTexture[blockID][5];

				            break;

				        case 7:
				            /* Placa vertical centrada en Z */

				            slabFaceTextureID[2] = slabSideTextureID;
				            slabFaceTextureID[3] = slabSideTextureID;
				            slabFaceTextureID[4] = slabSideTextureID;
				            slabFaceTextureID[5] = slabSideTextureID;

				            slabFaceTextureID[0] = blockFaceTexture[blockID][4];
				            slabFaceTextureID[1] = blockFaceTexture[blockID][5];

				            break;
				    }

                    /* Transformar y copiar los vértices del modelo */

                    for (i = 0; i < slabVertexCount; i++)
                    {
                        slabX = slabVertices[i].x;
                        slabY = slabVertices[i].y;
                        slabZ = slabVertices[i].z;

                        switch (slabOrientation)
                        {
                            case 1:
                                slabY = 1.0f - slabY;
                                slabZ = 1.0f - slabZ;
                                break;

                            case 2:
                                slabX = slabY;
                                slabY = 1.0f - slabVertices[i].x;
                                break;

                            case 3:
                                slabX = 1.0f - slabY;
                                slabY = slabVertices[i].x;
                                break;

                            case 4:
                                slabY = 1.0f - slabZ;
                                slabZ = slabVertices[i].y;
                                break;

                            case 5:
                                slabY = slabZ;
                                slabZ = 1.0f - slabVertices[i].y;
                                break;

                            case 6:
                                /* Placa vertical centrada en X */

                                slabX = 0.25f + slabY;
                                slabY = 1.0f - slabVertices[i].x;
                                break;

                            case 7:
                                /* Placa vertical centrada en Z */

                                slabY = 1.0f - slabZ;
                                slabZ = 0.25f + slabVertices[i].y;
                                break;

                            default:
                                break;
                        }

                        model.AddVertex(
                            Vector3(
                                slabX + (float)x,
                                slabY + (float)y,
                                slabZ + (float)z
                            )
                        );
                    }
				    /* Copiar coordenadas UV */

				    for (slabIndex = 0;
				         slabIndex < slabTexCoordCount;
				         slabIndex++)
				    {
				        model.AddTexCoord(
				            slabTexCoords[slabIndex].u,
				            slabTexCoords[slabIndex].v
				        );
				    }

				    /* Copiar triángulos usando la textura de SLAB */

				    for (slabIndex = 0;
				         slabIndex < slabTriangleCount;
				         slabIndex++)
				    {
				                slabTA = slabTriangles[slabIndex].ta;
        						slabTB = slabTriangles[slabIndex].tb;
						        slabTC = slabTriangles[slabIndex].tc;

						        

							        /*
						            Obtener vertices transformados del modelo.
							        */
						        meshVertices = model.GetVertices();

						        slabEdge1.x =
						            meshVertices[slabTriangles[slabIndex].b + 	slabBaseVertex].x -
						            meshVertices[slabTriangles[slabIndex].a + slabBaseVertex].x;

        						slabEdge1.y =
						            meshVertices[slabTriangles[slabIndex].b + slabBaseVertex].y -
						            meshVertices[slabTriangles[slabIndex].a + slabBaseVertex].y;

						        slabEdge1.z =
						            meshVertices[slabTriangles[slabIndex].b + slabBaseVertex].z -
						            meshVertices[slabTriangles[slabIndex].a + slabBaseVertex].z;

						        slabEdge2.x =
						            meshVertices[slabTriangles[slabIndex].c + slabBaseVertex].x -
						            meshVertices[slabTriangles[slabIndex].a + slabBaseVertex].x;

						        slabEdge2.y =
						            meshVertices[slabTriangles[slabIndex].c + slabBaseVertex].y -
						            meshVertices[slabTriangles[slabIndex].a + slabBaseVertex].y;

						        slabEdge2.z =
						            meshVertices[slabTriangles[slabIndex].c + slabBaseVertex].z -
						            meshVertices[slabTriangles[slabIndex].a + slabBaseVertex].z;

        						/*
						            Producto vectorial: normal de la cara.
						        */
						        slabNormal.x =
						            slabEdge1.y * slabEdge2.z -
						            slabEdge1.z * slabEdge2.y;

						        slabNormal.y =
						            slabEdge1.z * slabEdge2.x -
						            slabEdge1.x * slabEdge2.z;

						        slabNormal.z =
						            slabEdge1.x * slabEdge2.y -
						            slabEdge1.y * slabEdge2.x;

						        slabAbsX = (float)fabs(slabNormal.x);
						        slabAbsY = (float)fabs(slabNormal.y);
						        slabAbsZ = (float)fabs(slabNormal.z);

        						/*
					            Determinar la cara:
            					0 Z-
					            1 Z+
					            2 X-
					            3 X+
					            4 Y+
					            5 Y-
						        */
						        if (slabAbsZ >= slabAbsX &&
						            slabAbsZ >= slabAbsY)
						        {
						            if (slabNormal.z < 0.0f)
						                slabFace = 0;
						            else
						                slabFace = 1;
						        }
						        else if (slabAbsX >= slabAbsY)
						        {
						            if (slabNormal.x < 0.0f)
						                slabFace = 2;
						            else
						                slabFace = 3;
						        }
						        else
						        {
						            if (slabNormal.y > 0.0f)
						                slabFace = 4;
						            else
						                slabFace = 5;
						        }

						        /* Obtener textura correspondiente a la cara */

						        slabTextureID = slabFaceTextureID[slabFace];



						        slabRotation = blockFaceRotation[blockID][slabFace];

						        /*
					            Obtener UV originales de los tres vértices.
						        */
						        if (slabTA >= 0 &&
						            slabTB >= 0 &&
						            slabTC >= 0)
						        {
            						slabU[0] = slabTexCoords[slabTriangles[slabIndex].ta].u;
						            slabV[0] = slabTexCoords[slabTriangles[slabIndex].ta].v;

						            slabU[1] = slabTexCoords[slabTriangles[slabIndex].tb].u;
						            slabV[1] = slabTexCoords[slabTriangles[slabIndex].tb].v;

						            slabU[2] = slabTexCoords[slabTriangles[slabIndex].tc].u;
						            slabV[2] = slabTexCoords[slabTriangles[slabIndex].tc].v;

						            /*
					                Rotar UV alrededor del centro de la textura.
					                Se utiliza la misma convención que los bloques.
						            */
						            if (slabRotation != 0 &&
    									(slabFace == 4 || slabFace == 5))
						            {
						                int k;

						                for (k = 0; k < 3; k++)
						                {
						                    float oldU;
						                    float oldV;

						                    oldU = slabU[k];
						                    oldV = slabV[k];

						                    if (slabRotation == 1)
						                    {
						                        slabU[k] = oldV;
						                        slabV[k] = 1.0f - oldU;
						                    }
						                    else if (slabRotation == 2)
						                    {
                        						slabU[k] = 1.0f - oldU;
                        						slabV[k] = 1.0f - oldV;
						                    }
						                    else if (slabRotation == 3)
                    						{
						                        slabU[k] = 1.0f - oldV;
                        						slabV[k] = oldU;
                    						}
                						}
            						}

            						/*
              						  	Agregar coordenadas UV independientes.
            						*/
            						slabTA = model.GetTexCoordCount();
						            model.AddTexCoord(slabU[0], slabV[0]);

						            slabTB = model.GetTexCoordCount();
						            model.AddTexCoord(slabU[1], slabV[1]);

						            slabTC = model.GetTexCoordCount();
						            model.AddTexCoord(slabU[2], slabV[2]);
						        }
						        model.AddTriangle(
						            slabTriangles[slabIndex].a + slabBaseVertex,
						            slabTriangles[slabIndex].b + slabBaseVertex,
						            slabTriangles[slabIndex].c + slabBaseVertex,
						            slabTA,
						            slabTB,
						            slabTC,
						            slabTextureID,
						            slabTriangles[slabIndex].color
						        );
				  	 	}

 				   		continue;
					}

                vertices[0] = Vector3((float)x,     (float)y,     (float)z);
                vertices[1] = Vector3((float)(x+1), (float)y,     (float)z);
                vertices[2] = Vector3((float)(x+1), (float)(y+1), (float)z);
                vertices[3] = Vector3((float)x,     (float)(y+1), (float)z);

                vertices[4] = Vector3((float)x,     (float)y,     (float)(z+1));
                vertices[5] = Vector3((float)(x+1), (float)y,     (float)(z+1));
                vertices[6] = Vector3((float)(x+1), (float)(y+1), (float)(z+1));
                vertices[7] = Vector3((float)x,     (float)(y+1), (float)(z+1));
                orientation = GetOrientation(x, y, z);

                /* Rotar la geometria del bloque completo */
                for (vertexIndex = 0; vertexIndex < 8; vertexIndex++)
                {
                    oldX = vertices[vertexIndex].x - (float)x;
                    oldY = vertices[vertexIndex].y - (float)y;
                    oldZ = vertices[vertexIndex].z - (float)z;

                    if (orientation == 1)
                    {
                        /* Rotacion de 90 grados en X */
                        vertices[vertexIndex].x = (float)x + oldX;
                        vertices[vertexIndex].y = (float)y + oldZ;
                        vertices[vertexIndex].z = (float)z + 1.0f - oldY;
                    }
                    else if (orientation == 2)
                    {
                        /* Rotacion de 90 grados en Z */
                        vertices[vertexIndex].x = (float)x + oldY;
                        vertices[vertexIndex].y = (float)y + 1.0f - oldX;
                        vertices[vertexIndex].z = (float)z + oldZ;
                    }
                    else if (orientation == 3)
                    {
                        /* Inversion de 180 grados en X */
                        vertices[vertexIndex].x = (float)x + oldX;
                        vertices[vertexIndex].y = (float)y + 1.0f - oldY;
                        vertices[vertexIndex].z = (float)z + 1.0f - oldZ;
                    }
                }
				// Bloque WIREFRAME: solamente aristas.
				if (blockID == Block::WIREFRAME)
				{
				    vertexBase = model.GetVertexCount();

				    for (i = 0; i < 8; i++)
				    {
			        if (!model.AddVertex(vertices[i]))
			            return 0;
				    }

			    // Cara frontal.
			    if (!model.AddLine(vertexBase + 0, vertexBase + 1, 15))
			        return 0;
			    if (!model.AddLine(vertexBase + 1, vertexBase + 2, 15))
			        return 0;
			    if (!model.AddLine(vertexBase + 2, vertexBase + 3, 15))
			        return 0;
			    if (!model.AddLine(vertexBase + 3, vertexBase + 0, 15))
			        return 0;

    			// Cara trasera.
			    if (!model.AddLine(vertexBase + 4, vertexBase + 5, 15))
			        return 0;
			    if (!model.AddLine(vertexBase + 5, vertexBase + 6, 15))
			        return 0;
			    if (!model.AddLine(vertexBase + 6, vertexBase + 7, 15))
			        return 0;
			    if (!model.AddLine(vertexBase + 7, vertexBase + 4, 15))
			        return 0;

			    // Uniones entre ambas caras.
			    if (!model.AddLine(vertexBase + 0, vertexBase + 4, 15))
			        return 0;
			    if (!model.AddLine(vertexBase + 1, vertexBase + 5, 15))
			        return 0;
			    if (!model.AddLine(vertexBase + 2, vertexBase + 6, 15))
			        return 0;
			    if (!model.AddLine(vertexBase + 3, vertexBase + 7, 15))
			        return 0;

			    continue;
			}

			for (face = 0; face < 6; face++)
                {

 					sourceFace = orientationFaceMap[orientation][face];


                    nx = x + neighborOffset[face][0];
                    ny = y + neighborOffset[face][1];
                    nz = z + neighborOffset[face][2];

                    neighborID = GetBlock(nx, ny, nz);

					if (neighborID >= Block::GRASS &&
					    neighborID <= Block::WOOD &&
					    (neighborID != Block::GLASS ||
					     blockID == Block::GLASS ||
					     blockID == Block::SLABGLASS))
					    continue;

					if (neighborID == Block::SLABGLASS &&
					    (blockID == Block::GLASS ||
					     blockID == Block::SLABGLASS))
					    continue;

                    vertexBase = model.GetVertexCount();
                    texBase = model.GetTexCoordCount();

                    for (i = 0; i < 4; i++)
                    {
                        if (!model.AddVertex(
                            vertices[faceVertices[sourceFace][i]]))
                            return 0;

                        rotation = blockFaceRotation[blockID][sourceFace];

                        uvIndex = i;

                        if (rotation == 1)
                            uvIndex = (i + 3) % 4;
                        else if (rotation == 2)
                            uvIndex = (i + 2) % 4;
                        else if (rotation == 3)
                            uvIndex = (i + 1) % 4;

                        u = faceUV[sourceFace][uvIndex][0];
                        v = faceUV[sourceFace][uvIndex][1];

                        if (!model.AddTexCoord(u, v))
                            return 0;
                    }

                    a = vertexBase;
                    b = vertexBase + 1;
                    c = vertexBase + 2;
                    d = vertexBase + 3;

                    if (!model.AddTriangle(
                        a, b, c,
                        texBase, texBase + 1, texBase + 2,
                        blockFaceTexture[blockID][sourceFace], 14))
                        return 0;

                    if (!model.AddTriangle(
                        a, c, d,
                        texBase, texBase + 2, texBase + 3,
                        blockFaceTexture[blockID][sourceFace], 14))
                        return 0;
                }
            }
        }
    }

    return 1;
}

