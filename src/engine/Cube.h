#ifndef CUBE_H
#define CUBE_H

#include "Renderer.h"
#include "Camera.h"
#include "Matrix.h"
#include "../graphics/ZBuffer.h"

class Cube
{
public:
    static void Draw(
        Renderer &renderer,
        ZBuffer &zbuffer,
        Camera &camera,
        float angleX,
        float angleY
    );
};

#endif
