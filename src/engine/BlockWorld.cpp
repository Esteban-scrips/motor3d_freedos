
#include "BlockWorld.h"
#include "Vector.h"
#include <stdlib.h>

BlockWorld::BlockWorld(int w, int h, int d)
{
    width = w;
    height = h;
    depth = d;

    blocks = 0;

    if (w <= 0 || h <= 0 || d <= 0)
        return;

    blocks = (unsigned char *)malloc(
        (unsigned long)w * h * d
    );

    if (blocks)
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
}

int BlockWorld::IsValid() const
{
    return blocks != 0;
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
    unsigned long count;

    if (w <= 0 || h <= 0 || d <= 0)
        return 0;

    count = (unsigned long)w * h * d;

    newBlocks = (unsigned char *)malloc(count);

    if (!newBlocks)
        return 0;

    if (blocks)
        free(blocks);

    width = w;
    height = h;
    depth = d;
    blocks = newBlocks;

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

    if (!blocks)
        return;

    count = (unsigned long)width * height * depth;

    for (i = 0; i < count; i++)
        blocks[i] = Block::EMPTY;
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

	if (blockID < Block::EMPTY || blockID > Block::STONEL)
        return 0;

    blocks[GetIndex(x, y, z)] =
        (unsigned char)blockID;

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

int BlockWorld::BuildMesh(Model &model) const
{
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
	static const int blockFaceTexture[11][6] =
	{	
    	// Z-  Z+  X-  X+  Y+  Y-
    	{  0,  0,  0,  0,  0,  0 }, // EMPTY
    	{  25,  25,  25,  25,  0,  26 }, // GRASS
    	{  1,  1,  1,  1,  1,  1 }, // GLASS
    	{  2,  2,  2,  2,  2,  2 }, // LEAVES
    	{  3,  3,  3,  3,  3,  3 }, // REGRBL
    	{  4,  4,  4,  4,  4,  4 }, // STONEK
    	{  5,  5,  5,  5,  5,  5 }, // STONE
    	{  6,  6,  6,  6,  6,  6 }, // WOOD
    	{  0,  0,  0,  0,  0,  0 },  // WIREFRAME
		{ 24, 24, 24, 24, 24, 24 },  // BRICK
		{ 32, 32, 32, 32, 32, 32 }  // STONEL
	};
    static const int blockFaceRotation[11][6] =
	{
    	// Z-  Z+  X-  X+  Y+  Y-
    	{  0,  0,  0,  0,  0,  0 }, // EMPTY
    	{  1,  0,  1,  0,  0,  0 }, // GRASS
    	{  0,  0,  0,  0,  0,  0 }, // GLASS
    	{  1,  0,  1,  0,  0,  0 }, // LEAVES
    	{  0,  0,  0,  0,  0,  0 }, // REGRBL
    	{  0,  0,  0,  0,  0,  0 }, // STONEK
    	{  0,  0,  0,  0,  0,  0 }, // STONE
    	{  3,  0,  3,  0,  0,  0 }, // WOOD
    	{  0,  0,  0,  0,  0,  0 },  // WIREFRAME
		{  1,  0,  1,  0,  0,  0 }, // BRICK
		{  1,  0,  1,  0,  0,  0 } // STONEL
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
	
    int a, b, c, d;
    int nx, ny, nz;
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

                if (!Block::IsSolid(blockID) &&
    				blockID != Block::WIREFRAME)
    				continue;

				textureID = Block::GetTextureID(blockID);

                vertices[0] = Vector3((float)x,     (float)y,     (float)z);
                vertices[1] = Vector3((float)(x+1), (float)y,     (float)z);
                vertices[2] = Vector3((float)(x+1), (float)(y+1), (float)z);
                vertices[3] = Vector3((float)x,     (float)(y+1), (float)z);

                vertices[4] = Vector3((float)x,     (float)y,     (float)(z+1));
                vertices[5] = Vector3((float)(x+1), (float)y,     (float)(z+1));
                vertices[6] = Vector3((float)(x+1), (float)(y+1), (float)(z+1));
                vertices[7] = Vector3((float)x,     (float)(y+1), (float)(z+1));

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
                    nx = x + neighborOffset[face][0];
                    ny = y + neighborOffset[face][1];
                    nz = z + neighborOffset[face][2];

                    neighborID = GetBlock(nx, ny, nz);

					if (neighborID >= Block::GRASS &&
					    neighborID <= Block::WOOD &&
    					(neighborID != Block::GLASS ||
     					blockID == Block::GLASS))
					    continue;

                    vertexBase = model.GetVertexCount();
                    texBase = model.GetTexCoordCount();

                    for (i = 0; i < 4; i++)
                    {
                        if (!model.AddVertex(
                            vertices[faceVertices[face][i]]))
                            return 0;

                        rotation = blockFaceRotation[blockID][face];

						uvIndex = i;

						if (rotation == 1)
						    uvIndex = (i + 3) % 4;
						else if (rotation == 2)
						    uvIndex = (i + 2) % 4;
						else if (rotation == 3)
						    uvIndex = (i + 1) % 4;

						u = faceUV[face][uvIndex][0];
						v = faceUV[face][uvIndex][1];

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
                        blockFaceTexture[blockID][face], 14))
                        return 0;

                    if (!model.AddTriangle(
                        a, c, d,
                        texBase, texBase + 2, texBase + 3,
                        blockFaceTexture[blockID][face], 14))
                        return 0;
                }
            }
        }
    }

    return 1;
}

