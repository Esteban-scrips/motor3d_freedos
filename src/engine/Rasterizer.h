#ifndef RASTERIZER_H
#define RASTERIZER_H

#include "Renderer.h"
#include "../graphics/ZBuffer.h"
#include "../graphics/Texture.h"

class Rasterizer
{
public:
    static void DrawTriangle(
        Renderer &renderer,
        ZBuffer &zbuffer,
        int x0, int y0, float z0,
        int x1, int y1, float z1,
        int x2, int y2, float z2,
        unsigned char color
    );

    static void DrawTexturedTriangle(
        Renderer &renderer,
        ZBuffer &zbuffer,
        Texture &texture,
        int transparent,

        int x0, int y0, float z0, float u0, float v0,
        int x1, int y1, float z1, float u1, float v1,
        int x2, int y2, float z2, float u2, float v2
    );
};

#endif

