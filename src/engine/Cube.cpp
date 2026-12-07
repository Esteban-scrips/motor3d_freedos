
#include "Cube.h"
#include "Rasterizer.h"

static const Vector3 CubeVertices[8] =
{
    Vector3(-1.0f, -1.0f, -1.0f),
    Vector3( 1.0f, -1.0f, -1.0f),
    Vector3( 1.0f,  1.0f, -1.0f),
    Vector3(-1.0f,  1.0f, -1.0f),

    Vector3(-1.0f, -1.0f,  1.0f),
    Vector3( 1.0f, -1.0f,  1.0f),
    Vector3( 1.0f,  1.0f,  1.0f),
    Vector3(-1.0f,  1.0f,  1.0f)
};

static const int CubeFaces[6][4] =
{
    {0, 3, 2, 1},
    {4, 5, 6, 7},
    {0, 4, 7, 3},
    {1, 2, 6, 5},
    {3, 7, 6, 2},
    {0, 1, 5, 4}
};

static const unsigned char FaceColors[6] =
{
    5, 13, 9, 3, 14, 6
};

void Cube::Draw(
    Renderer &renderer,
    ZBuffer &zbuffer,
    Camera &camera,
    float angleX,
    float angleY
)
{
    Vector3 transformed[8];

    int screenX[8];
    int screenY[8];
    float depth[8];

    Matrix4 rotationX;
    Matrix4 rotationY;
    Matrix4 rotation;

    int i;
    int face;

    rotationX.RotateX(angleX);
    rotationY.RotateY(angleY);

    rotation = rotationY * rotationX;

    // Transformar y proyectar los vertices.
    for (i = 0; i < 8; i++)
    {
        transformed[i] =
            rotation.Transform(CubeVertices[i]);

        if (!camera.Project(
            transformed[i],
            renderer.GetWidth(),
            renderer.GetHeight(),
            screenX[i],
            screenY[i],
            depth[i]))
        {
            return;
        }
    }

    // Backface Culling.
    for (face = 0; face < 6; face++)
    {
        int a, b, c, d;
        float area;

        a = CubeFaces[face][0];
        b = CubeFaces[face][1];
        c = CubeFaces[face][2];
        d = CubeFaces[face][3];

        area =
            (float)(screenX[b] - screenX[a]) *
            (float)(screenY[c] - screenY[a]) -
            (float)(screenY[b] - screenY[a]) *
            (float)(screenX[c] - screenX[a]);

        if (area <= 0.0f)
            continue;

        Rasterizer::DrawTriangle(
            renderer, zbuffer,
            screenX[a], screenY[a], depth[a],
            screenX[b], screenY[b], depth[b],
            screenX[c], screenY[c], depth[c],
            FaceColors[face]
        );

        Rasterizer::DrawTriangle(
            renderer, zbuffer,
            screenX[a], screenY[a], depth[a],
            screenX[c], screenY[c], depth[c],
            screenX[d], screenY[d], depth[d],
            FaceColors[face]
        );
    }
}

