
#include "Texture.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Texture::Texture()
{
    width = 0;
    height = 0;
    pixels = 0;

    memset(palette, 0, sizeof(palette));
}

Texture::~Texture()
{
    Clear();
}

void Texture::Clear()
{
    if (pixels)
        free(pixels);

    pixels = 0;
    width = 0;
    height = 0;

    memset(palette, 0, sizeof(palette));
}

int Texture::LoadPCX(const char *filename)
{
    FILE *file;
    unsigned char header[128];
    unsigned char *data;
    unsigned char value;
    unsigned char count;
    int xmin, ymin, xmax, ymax;
    int bytesPerLine;
    int bitsPerPixel;
    int planes;
    int imageSize;
    int decoded;
    int i;

    if (!filename)
        return 0;

    file = fopen(filename, "rb");

    if (!file)
        return 0;

    if (fread(header, 1, 128, file) != 128)
    {
        fclose(file);
        return 0;
    }

    if (header[0] != 10 ||
        header[2] != 1 ||
        header[3] != 8 ||
        header[65] != 1)
    {
        fclose(file);
        return 0;
    }

    bitsPerPixel = header[3];
    planes = header[65];

    if (bitsPerPixel != 8 || planes != 1)
    {
        fclose(file);
        return 0;
    }

    xmin = header[4] | (header[5] << 8);
    ymin = header[6] | (header[7] << 8);
    xmax = header[8] | (header[9] << 8);
    ymax = header[10] | (header[11] << 8);

    width = xmax - xmin + 1;
    height = ymax - ymin + 1;

    bytesPerLine = header[66] | (header[67] << 8);

    if (width <= 0 || height <= 0 ||
        bytesPerLine < width ||
        width > 4096 || height > 4096)
    {
        width = 0;
        height = 0;
        fclose(file);
        return 0;
    }

    imageSize = width * height;

    data = (unsigned char *)malloc(imageSize);

    if (!data)
    {
        width = 0;
        height = 0;
        fclose(file);
        return 0;
    }

    decoded = 0;

    while (decoded < bytesPerLine * height)
    {
        if (fread(&value, 1, 1, file) != 1)
            break;

        if ((value & 0xC0) == 0xC0)
        {
            count = value & 0x3F;

            if (fread(&value, 1, 1, file) != 1)
                break;
        }
        else
        {
            count = 1;
        }

        for (i = 0; i < count; i++)
        {
            int row;
            int column;

            row = decoded / bytesPerLine;
            column = decoded % bytesPerLine;

            if (row < height && column < width)
                data[row * width + column] = value;

            decoded++;
        }
    }

    if (decoded < bytesPerLine * height)
    {
        free(data);
        width = 0;
        height = 0;
        fclose(file);
        return 0;
    }

    pixels = (unsigned char *)malloc(imageSize);

    if (!pixels)
    {
        free(data);
        width = 0;
        height = 0;
        fclose(file);
        return 0;
    }

    memcpy(pixels, data, imageSize);
    free(data);

    /* Leer paleta VGA del final del archivo. */

    fseek(file, -769L, SEEK_END);

    if (fgetc(file) != 12 ||
        fread(palette, 1, 768, file) != 768)
    {
        Clear();
        fclose(file);
        return 0;
    }

    fclose(file);

    return 1;
}

int Texture::IsValid() const
{
    return pixels != 0 && width > 0 && height > 0;
}

int Texture::GetWidth() const
{
    return width;
}

int Texture::GetHeight() const
{
    return height;
}

unsigned char Texture::GetPixel(int x, int y) const
{
    if (!pixels || x < 0 || y < 0 ||
        x >= width || y >= height)
        return 0;

    return pixels[y * width + x];
}

unsigned char *Texture::GetPixels()
{
    return pixels;
}

const unsigned char *Texture::GetPalette() const
{
    return palette;
}

int Texture::ConvertPalette(
    const unsigned char *targetPalette,
    int colorCount
)
{
    unsigned char sourcePalette[768];
    unsigned char colorMap[256];

    int i;
    int j;

    if (!pixels || !targetPalette)
        return 0;

    if (colorCount < 1 || colorCount > 256)
        return 0;

    memcpy(sourcePalette, palette, 768);

    for (i = 0; i < 256; i++)
    {
        int bestIndex;
        int bestDistance;

        bestIndex = 0;
        bestDistance = 2147483647;

        for (j = 0; j < colorCount; j++)
        {
            int dr, dg, db;
            int distance;

            dr = (int)sourcePalette[i * 3] -
                 (int)targetPalette[j * 3];

            dg = (int)sourcePalette[i * 3 + 1] -
                 (int)targetPalette[j * 3 + 1];

            db = (int)sourcePalette[i * 3 + 2] -
                 (int)targetPalette[j * 3 + 2];

            distance = dr * dr + dg * dg + db * db;

            if (distance < bestDistance)
            {
                bestDistance = distance;
                bestIndex = j;
            }
        }

        colorMap[i] = (unsigned char)bestIndex;
    }

    for (i = 0; i < width * height; i++)
        pixels[i] = colorMap[pixels[i]];

    memcpy(palette, targetPalette, 768);

    return 1;
}

