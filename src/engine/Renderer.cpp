
#include "Renderer.h"
#include <stdlib.h>
#include <stdio.h>

Renderer::Renderer(int w, int h)
{
    width = w;
    height = h;
    pixels = 0;

    if (width <= 0 || height <= 0)
        return;

    pixels = (unsigned char *)malloc(
        (unsigned long)width * (unsigned long)height
    );
}

Renderer::~Renderer()
{
    if (pixels != 0)
    {
        free(pixels);
        pixels = 0;
    }
}

int Renderer::IsValid() const
{
    return pixels != 0;
}

int Renderer::GetWidth() const
{
    return width;
}

int Renderer::GetHeight() const
{
    return height;
}

unsigned char *Renderer::GetBuffer()
{
    return pixels;
}

void Renderer::Clear(unsigned char color)
{
    int i;
    int total;

    if (pixels == 0)
        return;

    total = width * height;

    for (i = 0; i < total; i++)
        pixels[i] = color;
}

void Renderer::PutPixel(
    int x,
    int y,
    unsigned char color
)
{
    if (pixels == 0)
        return;

    if (x < 0 || x >= width ||
        y < 0 || y >= height)
        return;

    pixels[y * width + x] = color;
}

void Renderer::DrawLine(
    int x1, int y1,
    int x2, int y2,
    unsigned char color
)
{
    int dx, dy;
    int sx, sy;
    int err;
    int e2;

    dx = abs(x2 - x1);
    dy = abs(y2 - y1);

    sx = (x1 < x2) ? 1 : -1;
    sy = (y1 < y2) ? 1 : -1;

    err = dx - dy;

    while (1)
    {
        PutPixel(x1, y1, color);

        if (x1 == x2 && y1 == y2)
            break;

        e2 = 2 * err;

        if (e2 > -dy)
        {
            err -= dy;
            x1 += sx;
        }

        if (e2 < dx)
        {
            err += dx;
            y1 += sy;
        }
    }
}

void Renderer::FillTriangle(
    int x1, int y1,
    int x2, int y2,
    int x3, int y3,
    unsigned char color
)
{
    int minX, maxX;
    int minY, maxY;
    int x, y;

    float area;
    float w0, w1, w2;

    if (pixels == 0)
        return;

    minX = x1;
    if (x2 < minX) minX = x2;
    if (x3 < minX) minX = x3;

    maxX = x1;
    if (x2 > maxX) maxX = x2;
    if (x3 > maxX) maxX = x3;

    minY = y1;
    if (y2 < minY) minY = y2;
    if (y3 < minY) minY = y3;

    maxY = y1;
    if (y2 > maxY) maxY = y2;
    if (y3 > maxY) maxY = y3;

    if (minX < 0) minX = 0;
    if (minY < 0) minY = 0;

    if (maxX >= width) maxX = width - 1;
    if (maxY >= height) maxY = height - 1;

    if (minX > maxX || minY > maxY)
        return;

    area =
        (float)(x2 - x1) * (float)(y3 - y1) -
        (float)(y2 - y1) * (float)(x3 - x1);

    if (area == 0.0f)
        return;

    for (y = minY; y <= maxY; y++)
    {
        for (x = minX; x <= maxX; x++)
        {
            w0 =
                (float)(x2 - x) * (float)(y3 - y) -
                (float)(y2 - y) * (float)(x3 - x);

            w1 =
                (float)(x3 - x) * (float)(y1 - y) -
                (float)(y3 - y) * (float)(x1 - x);

            w2 = area - w0 - w1;

            if (area > 0.0f)
            {
                if (w0 >= 0.0f &&
                    w1 >= 0.0f &&
                    w2 >= 0.0f)
                    PutPixel(x, y, color);
            }
            else
            {
                if (w0 <= 0.0f &&
                    w1 <= 0.0f &&
                    w2 <= 0.0f)
                    PutPixel(x, y, color);
            }
        }
    }
}

int Renderer::SavePPM(const char *filename)
{
    FILE *file;
    int i;
    int total;

    if (pixels == 0 || filename == 0)
        return 0;

    file = fopen(filename, "wb");

    if (file == 0)
        return 0;

    fprintf(file, "P6\n%d %d\n255\n", width, height);

    total = width * height;

    for (i = 0; i < total; i++)
    {
        unsigned char rgb[3];

        rgb[0] = pixels[i];
        rgb[1] = pixels[i];
        rgb[2] = pixels[i];

        fwrite(rgb, 1, 3, file);
    }

    fclose(file);

    return 1;
}

