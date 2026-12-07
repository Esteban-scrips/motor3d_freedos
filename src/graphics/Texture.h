
#ifndef TEXTURE_H
#define TEXTURE_H

class Texture
{
private:
    int width;
    int height;

    unsigned char *pixels;
    unsigned char palette[768];

public:
    Texture();
    ~Texture();

    void Clear();

    int LoadPCX(const char *filename);

    int IsValid() const;

    int GetWidth() const;
    int GetHeight() const;

    unsigned char GetPixel(int x, int y) const;

    unsigned char *GetPixels();
    const unsigned char *GetPalette() const;

    int ConvertPalette(
        const unsigned char *targetPalette,
        int colorCount
    );
};

#endif

