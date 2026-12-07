
#include "OBJLoader.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ParseOBJIndex(
    const char *text,
    int count
)
{
    char *end;
    long index;

    if (!text || !text[0])
        return -1;

    index = strtol(text, &end, 10);

    if (end == text || *end != 0 || index == 0)
        return -1;

    if (index > 0)
        index--;

    else
        index = count + index;

    if (index < 0 || index >= count)
        return -1;

    return (int)index;
}

static int ParseFaceToken(
    char *token,
    int vertexCount,
    int texCoordCount,
    int *vertexIndex,
    int *texCoordIndex
)
{
    char *firstSlash;
    char *secondSlash;

    firstSlash = strchr(token, '/');

    if (!firstSlash)
    {
        *vertexIndex = ParseOBJIndex(
            token, vertexCount
        );

        *texCoordIndex = -1;

        return *vertexIndex >= 0;
    }

    *firstSlash = 0;

    *vertexIndex = ParseOBJIndex(
        token, vertexCount
    );

    if (*vertexIndex < 0)
        return 0;

    secondSlash = strchr(firstSlash + 1, '/');

    if (secondSlash)
        *secondSlash = 0;

    if (firstSlash[1] == 0)
    {
        *texCoordIndex = -1;
        return 1;
    }

    *texCoordIndex = ParseOBJIndex(
        firstSlash + 1,
        texCoordCount
    );

    return *texCoordIndex >= 0;
}

int OBJLoader::Load(const char *filename, Model &model)
{
    FILE *file;
    char line[512];
    char *token;
    unsigned char currentColor;

    model.Clear();

    file = fopen(filename, "r");

    if (!file)
        return 0;

    currentColor = 14;

    while (fgets(line, sizeof(line), file))
    {
        token = strtok(line, " \t\r\n");

        if (!token)
            continue;

        if (token[0] == '#')
        {
            char *word;

            word = strtok(0, " \t\r\n");

            if (word && strcmp(word, "color") == 0)
            {
                word = strtok(0, " \t\r\n");

                if (word)
                {
                    int value;

                    value = atoi(word);

                    if (value >= 0 && value <= 255)
                        currentColor = (unsigned char)value;
                }
            }

            continue;
        }

        if (strcmp(token, "v") == 0)
        {
            float x, y, z;

            token = strtok(0, " \t\r\n");
            if (!token || sscanf(token, "%f", &x) != 1)
                continue;

            token = strtok(0, " \t\r\n");
            if (!token || sscanf(token, "%f", &y) != 1)
                continue;

            token = strtok(0, " \t\r\n");
            if (!token || sscanf(token, "%f", &z) != 1)
                continue;

            if (!model.AddVertex(Vector3(x, y, z)))
            {
                fclose(file);
                model.Clear();
                return 0;
            }
        }
        else if (strcmp(token, "vt") == 0)
        {
            float u, v;

            token = strtok(0, " \t\r\n");
            if (!token || sscanf(token, "%f", &u) != 1)
                continue;

            token = strtok(0, " \t\r\n");
            if (!token || sscanf(token, "%f", &v) != 1)
                continue;

            if (!model.AddTexCoord(u, v))
            {
                fclose(file);
                model.Clear();
                return 0;
            }
        }
        else if (strcmp(token, "f") == 0)
        {
            int faceVertices[64];
            int faceTexCoords[64];
            int faceCount;
            int i;
            int textured;
            int invalid;

            faceCount = 0;
            textured = 0;
            invalid = 0;

            while ((token = strtok(0, " \t\r\n")) != 0)
            {
                int vertexIndex;
                int texCoordIndex;

                if (token[0] == '#')
                    break;

                if (faceCount >= 64)
                {
                    invalid = 1;
                    break;
                }

                if (!ParseFaceToken(
                    token,
                    model.GetVertexCount(),
                    model.GetTexCoordCount(),
                    &vertexIndex,
                    &texCoordIndex))
                {
                    invalid = 1;
                    break;
                }

                faceVertices[faceCount] = vertexIndex;
                faceTexCoords[faceCount] = texCoordIndex;

                if (texCoordIndex >= 0)
                    textured++;

                faceCount++;
            }

            if (!invalid && faceCount >= 3)
            {
                /* Una cara debe tener UV en todos sus vértices
                   o no tener UV en ninguno. */
                if (textured != 0 && textured != faceCount)
                {
                    invalid = 1;
                }
            }

            if (!invalid && faceCount >= 3)
            {
                for (i = 1; i < faceCount - 1; i++)
                {
                    int a, b, c;
                    int ta, tb, tc;
                    int result;

                    a = faceVertices[0];
                    b = faceVertices[i];
                    c = faceVertices[i + 1];

                    ta = -1;
                    tb = -1;
                    tc = -1;

                    if (textured == faceCount)
                    {
                        ta = faceTexCoords[0];
                        tb = faceTexCoords[i];
                        tc = faceTexCoords[i + 1];
                    }

                    result = model.AddTriangle(
                        a, b, c,
                        ta, tb, tc,
                        currentColor
                    );

                    if (!result)
                    {
                        fclose(file);
                        model.Clear();
                        return 0;
                    }
                }
            }
        }
    }

    fclose(file);

    if (model.GetVertexCount() == 0 ||
        model.GetTriangleCount() == 0)
    {
        model.Clear();
        return 0;
    }

    return 1;
}

