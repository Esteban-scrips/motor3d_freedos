
#include "Model.h"

#include <stdlib.h>

Model::Model()
{
    vertices = 0;
    texCoords = 0;
    triangles = 0;

	lines = 0;
	lineCount = 0;
	lineCapacity = 0;

    vertexCount = 0;
    texCoordCount = 0;
    triangleCount = 0;

    vertexCapacity = 0;
    texCoordCapacity = 0;
    triangleCapacity = 0;
}

Model::~Model()
{
    Clear();
}

void Model::Clear()
{
    if (vertices)
        free(vertices);

    if (texCoords)
        free(texCoords);

    if (triangles)
        free(triangles);
	
	if (lines)
    	free(lines);
	

	lines = 0;
	lineCount = 0;
	lineCapacity = 0;
    
	vertices = 0;
    texCoords = 0;
    triangles = 0;

    vertexCount = 0;
    texCoordCount = 0;
    triangleCount = 0;

    vertexCapacity = 0;
    texCoordCapacity = 0;
    triangleCapacity = 0;
}

int Model::AddVertex(const Vector3 &vertex)
{
    if (vertexCount >= vertexCapacity)
    {
        int newCapacity;
        Vector3 *newVertices;

        newCapacity = vertexCapacity == 0 ?
                      128 : vertexCapacity * 2;

        newVertices = (Vector3 *)realloc(
            vertices,
            sizeof(Vector3) * newCapacity
        );

        if (!newVertices)
            return 0;

        vertices = newVertices;
        vertexCapacity = newCapacity;
    }

    vertices[vertexCount] = vertex;
    vertexCount++;

    return 1;
}

int Model::AddTexCoord(float u, float v)
{
    if (texCoordCount >= texCoordCapacity)
    {
        int newCapacity;
        ModelTexCoord *newCoords;

        newCapacity = texCoordCapacity == 0 ?
                      128 : texCoordCapacity * 2;

        newCoords = (ModelTexCoord *)realloc(
            texCoords,
            sizeof(ModelTexCoord) * newCapacity
        );

        if (!newCoords)
            return 0;

        texCoords = newCoords;
        texCoordCapacity = newCapacity;
    }

    texCoords[texCoordCount].u = u;
    texCoords[texCoordCount].v = v;

    texCoordCount++;

    return 1;
}

int Model::AddTriangle(int a, int b, int c)
{
    return AddTriangle(a, b, c, 14);
}

int Model::AddTriangle(
    int a,
    int b,
    int c,
    unsigned char color
)
{
    return AddTriangle(
        a, b, c,
        -1, -1, -1,
        -1,
        color
    );
}


int Model::AddTriangle(
    int a, int b, int c,
    int ta, int tb, int tc,
    unsigned char color
)
{
    return AddTriangle(
        a, b, c,
        ta, tb, tc,
        0,
        color
    );
}

int Model::AddTriangle(
    int a, int b, int c,
    int ta, int tb, int tc,
    int textureID,
    unsigned char color
)
{
    if (a < 0 || b < 0 || c < 0 ||
        a >= vertexCount ||
        b >= vertexCount ||
        c >= vertexCount)
        return 0;

    if (ta >= texCoordCount ||
        tb >= texCoordCount ||
        tc >= texCoordCount)
        return 0;

    if (triangleCount >= triangleCapacity)
    {
        int newCapacity;
        ModelTriangle *newTriangles;

        newCapacity = triangleCapacity == 0 ?
                      128 : triangleCapacity * 2;

        newTriangles = (ModelTriangle *)realloc(
            triangles,
            sizeof(ModelTriangle) * newCapacity
        );

        if (!newTriangles)
            return 0;

        triangles = newTriangles;
        triangleCapacity = newCapacity;
    }

    triangles[triangleCount].a = a;
    triangles[triangleCount].b = b;
    triangles[triangleCount].c = c;

    triangles[triangleCount].ta = ta;
    triangles[triangleCount].tb = tb;
    triangles[triangleCount].tc = tc;

    triangles[triangleCount].textureID = textureID;
    triangles[triangleCount].color = color;

    triangleCount++;

    return 1;
}

int Model::AddLine(
    int a,
    int b,
    unsigned char color
)
{
    ModelLine *newLines;
    int newCapacity;

    if (a < 0 || b < 0 ||
        a >= vertexCount || b >= vertexCount)
        return 0;

    if (lineCount >= lineCapacity)
    {
        newCapacity = lineCapacity == 0 ?
                      128 : lineCapacity * 2;

        newLines = (ModelLine *)realloc(
            lines,
            sizeof(ModelLine) * newCapacity
        );

        if (!newLines)
            return 0;

        lines = newLines;
        lineCapacity = newCapacity;
    }

    lines[lineCount].a = a;
    lines[lineCount].b = b;
    lines[lineCount].color = color;

    lineCount++;

    return 1;
}

int Model::GetVertexCount() const
{
    return vertexCount;
}

int Model::GetTexCoordCount() const
{
    return texCoordCount;
}

int Model::GetTriangleCount() const
{
    return triangleCount;
}

const Vector3 *Model::GetVertices() const
{
    return vertices;
}

const ModelTexCoord *Model::GetTexCoords() const
{
    return texCoords;
}

const ModelTriangle *Model::GetTriangles() const
{
    return triangles;
}
int Model::GetLineCount() const
{
    return lineCount;
}

const ModelLine *Model::GetLines() const
{
    return lines;
}
