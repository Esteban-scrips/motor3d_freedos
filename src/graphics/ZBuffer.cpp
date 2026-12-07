#include "ZBuffer.h"
#include <stdlib.h>

ZBuffer::ZBuffer(int w, int h)
{
    width = w;
    height = h;
    depth = 0;

    if (w <= 0 || h <= 0)
        return;

    depth = (float *)malloc(
        (unsigned long)w * h * sizeof(float)
    );
}

ZBuffer::~ZBuffer()
{
    if (depth != 0)
        free(depth);
}

int ZBuffer::IsValid() const
{
    return depth != 0;
}

void ZBuffer::Clear(float value)
{
    int i;
    int total;

    if (depth == 0)
        return;

    total = width * height;

    for (i = 0; i < total; i++)
        depth[i] = value;
}

float ZBuffer::Get(int x, int y)
{
    if (depth == 0)
        return 1.0e30f;

    if (x < 0 || y < 0 ||
        x >= width || y >= height)
        return 1.0e30f;

    return depth[y * width + x];
}

int ZBuffer::TestAndSet(int x, int y, float z)
{
    int position;

    if (depth == 0)
        return 0;

    if (x < 0 || y < 0 ||
        x >= width || y >= height)
        return 0;

    position = y * width + x;

    // Menor Z = más cerca de la cámara.
    if (z < depth[position])
    {
        depth[position] = z;
        return 1;
    }

    return 0;
}
float *ZBuffer::GetBuffer()
{
    return depth;
}
