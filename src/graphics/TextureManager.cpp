
#include "TextureManager.h"

#include <string.h>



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
    static unsigned char colors[MAX_TEXTURES * 256 * 3];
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

