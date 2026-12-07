
#include "TextureManager.h"

#include <string.h>

// ------------------------------------------------------------
// Archivos de texturas
// El orden determina el ID de cada textura
// ------------------------------------------------------------

static const char *textureFiles[] =
{
    "grass.pcx",    // 0
    "glass.pcx",    // 1
    "hoja.pcx",     // 2
    "regrbl.pcx",   // 3
    "stonek.pcx",   // 4
    "stone.pcx",    // 5
    "wood.pcx",     // 6

    "arir.pcx",     // 7
    "bb1.pcx",      // 8
    "bb2.pcx",      // 9
    "bb.pcx",       // 10
    "bcian.pcx",    // 11
    "bg1.pcx",      // 12
    "bg2.pcx",      // 13
    "bgl.pcx",      // 14
    "bgo.pcx",      // 15
    "bmage.pcx",    // 16
    "boran.pcx",    // 17
    "bpink.pcx",    // 18
    "bpurp.pcx",    // 19
    "bred.pcx",     // 20
    "bro.pcx",      // 21
    "bw.pcx",       // 22
    "byell.pcx",    // 23
    "brick.pcx",    // 24
    "dirg.pcx",     // 25
    "dir.pcx",      // 26
    "hojabr.pcx",   // 27
    "hojar.pcx",    // 28
    "hojay.pcx",    // 29
    "solu.pcx",     // 30
    "stoneb.pcx",   // 31
    "stonel.pcx",   // 32
    "tablab.pcx",   // 33
    "tabla.pcx",    // 34
    "tablaw.pcx",   // 35
    "woodb.pcx",    // 36
    "woodw.pcx",    // 37
    "wime.pcx"      // 38
};

#define TEXTURE_FILE_COUNT \
    (sizeof(textureFiles) / sizeof(textureFiles[0]))

TextureManager::TextureManager()
{
    paletteReady = 0;

    memset(palette, 0, sizeof(palette));
}

int TextureManager::LoadPCX(int id, const char *filename)
{
    if (id < 0 || id >= MAX_TEXTURES)
        return 0;

    if (paletteReady)
        return 0;

    return textures[id].LoadPCX(filename);
}


int TextureManager::BuildPalette()
{
    unsigned char colors[MAX_TEXTURES * 256 * 3];
    unsigned char targetPalette[768];
    unsigned char used[256];
    unsigned char *pixels;
    const unsigned char *sourcePalette;

    int colorCount;
    int pixelCount;
    int t, i, j;
    int found;

    if (paletteReady)
        return 0;

    colorCount = 0;

    memset(colors, 0, sizeof(colors));
    memset(targetPalette, 0, sizeof(targetPalette));

    for (t = 0; t < MAX_TEXTURES; t++)
    {
        if (!textures[t].IsValid())
            continue;

        memset(used, 0, sizeof(used));

        pixels = textures[t].GetPixels();
        sourcePalette = textures[t].GetPalette();

        pixelCount =
            textures[t].GetWidth() *
            textures[t].GetHeight();

        for (i = 0; i < pixelCount; i++)
            used[pixels[i]] = 1;

        for (i = 0; i < 256; i++)
        {
            if (!used[i])
                continue;

            found = 0;

            for (j = 0; j < colorCount; j++)
            {
                if (colors[j * 3] == sourcePalette[i * 3] &&
                    colors[j * 3 + 1] == sourcePalette[i * 3 + 1] &&
                    colors[j * 3 + 2] == sourcePalette[i * 3 + 2])
                {
                    found = 1;
                    break;
                }
            }

            if (!found)
            {
                if (colorCount >= TEXTURE_PALETTE_COLORS)
                    return 0;

                colors[colorCount * 3] =
                    sourcePalette[i * 3];

                colors[colorCount * 3 + 1] =
                    sourcePalette[i * 3 + 1];

                colors[colorCount * 3 + 2] =
                    sourcePalette[i * 3 + 2];

                colorCount++;
            }
        }
    }

    if (colorCount == 0)
        return 0;

    for (i = 0; i < colorCount; i++)
    {
        targetPalette[i * 3] = colors[i * 3];
        targetPalette[i * 3 + 1] = colors[i * 3 + 1];
        targetPalette[i * 3 + 2] = colors[i * 3 + 2];
    }
	
	/* Colores reservados para la interfaz */

	targetPalette[UI_BLACK_INDEX * 3] = 0;
	targetPalette[UI_BLACK_INDEX * 3 + 1] = 0;
	targetPalette[UI_BLACK_INDEX * 3 + 2] = 0;
	
	targetPalette[UI_WHITE_INDEX * 3] = 255;
	targetPalette[UI_WHITE_INDEX * 3 + 1] = 255;
	targetPalette[UI_WHITE_INDEX * 3 + 2] = 255;
	
	targetPalette[UI_YELLOW_INDEX * 3] = 255;
	targetPalette[UI_YELLOW_INDEX * 3 + 1] = 255;
	targetPalette[UI_YELLOW_INDEX * 3 + 2] = 0;
	
	targetPalette[UI_GRAY_INDEX * 3] = 128;
	targetPalette[UI_GRAY_INDEX * 3 + 1] = 128;
	targetPalette[UI_GRAY_INDEX * 3 + 2] = 128;	
	

    for (t = 0; t < MAX_TEXTURES; t++)
    {
        if (!textures[t].IsValid())
            continue;

        if (!textures[t].ConvertPalette(
            targetPalette,
            TEXTURE_PALETTE_COLORS))
            return 0;
    }

    memcpy(palette, targetPalette, 768);

    paletteReady = 1;

    return 1;
}


Texture *TextureManager::GetTexture(int id)
{
    if (id < 0 || id >= MAX_TEXTURES)
        return 0;

    if (!textures[id].IsValid())
        return 0;

    return &textures[id];
}

const Texture *TextureManager::GetTexture(int id) const
{
    if (id < 0 || id >= MAX_TEXTURES)
        return 0;

    if (!textures[id].IsValid())
        return 0;

    return &textures[id];
}

const unsigned char *TextureManager::GetPalette() const
{
    if (!paletteReady)
        return 0;

    return palette;
}

int TextureManager::IsValid(int id) const
{
    if (id < 0 || id >= MAX_TEXTURES)
        return 0;

    return textures[id].IsValid();
}

void TextureManager::SetBackgroundColor(
    unsigned char red,
    unsigned char green,
    unsigned char blue
)
{
    palette[765] = red;
    palette[766] = green;
    palette[767] = blue;
}

