
#ifndef MODEL_H
#define MODEL_H

#include "Vector.h"

struct ModelTexCoord
{
    float u;
    float v;
};

struct ModelTriangle
{
    int a;
    int b;
    int c;

    int ta;
    int tb;
    int tc;

    int textureID;

    unsigned char color;
};

struct ModelLine
{
    int a;
    int b;
    unsigned char color;
};

class Model
{
private:
    Vector3 *vertices;
    ModelTexCoord *texCoords;
    ModelTriangle *triangles;
	ModelLine *lines;

	int lineCount;
	int lineCapacity;
    int vertexCount;
    int texCoordCount;
    int triangleCount;

    int vertexCapacity;
    int texCoordCapacity;
    int triangleCapacity;

public:
    Model();
    ~Model();

    void Clear();

    int AddVertex(const Vector3 &vertex);
    int AddTexCoord(float u, float v);

    int AddTriangle(int a, int b, int c);
    int AddTriangle(int a, int b, int c, unsigned char color);

	int AddLine(int a, int b, unsigned char color);

	int GetLineCount() const;
	const ModelLine *GetLines() const;

    int AddTriangle(
    	int a, int b, int c,
   		int ta, int tb, int tc,
    	unsigned char color
	);

	int AddTriangle(
    	int a, int b, int c,
    	int ta, int tb, int tc,
    	int textureID,
    	unsigned char color
	);

    int GetVertexCount() const;
    int GetTexCoordCount() const;
    int GetTriangleCount() const;

    const Vector3 *GetVertices() const;
    const ModelTexCoord *GetTexCoords() const;
    const ModelTriangle *GetTriangles() const;
};

#endif

