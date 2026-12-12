
#ifndef TEXTUREMANAGER_H
#define TEXTUREMANAGER_H

#include "Texture.h"

#define MAX_TEXTURES 100
#define TEXTURE_PALETTE_COLORS 250

#define UI_BLACK_INDEX  250
#define UI_WHITE_INDEX  251
#define UI_YELLOW_INDEX 252
#define UI_GRAY_INDEX   253

#define BACKGROUND_PALETTE_INDEX 255

class TextureManager
{
private:
    Texture textures[MAX_TEXTURES];

    unsigned char palette[768];

    int paletteReady;

public:
    TextureManager();
	int BuildPalette();
    int LoadPCX(int id, const char *filename);

    Texture *GetTexture(int id);

    const Texture *GetTexture(int id) const;

    const unsigned char *GetPalette() const;

    int IsValid(int id) const;

    void SetBackgroundColor(
        unsigned char red,
        unsigned char green,
        unsigned char blue
    );
};

#endif

