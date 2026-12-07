
#ifndef RENDERER_H
#define RENDERER_H

class Renderer
{
private:
    int width;
    int height;
    unsigned char *pixels;

public:
    Renderer(int w, int h);
    ~Renderer();

    int IsValid() const;

    int GetWidth() const;
    int GetHeight() const;

    unsigned char *GetBuffer();

    void Clear(unsigned char color);
    void PutPixel(int x, int y, unsigned char color);

    void DrawLine(
        int x1, int y1,
        int x2, int y2,
        unsigned char color
    );

    void FillTriangle(
        int x1, int y1,
        int x2, int y2,
        int x3, int y3,
        unsigned char color
    );

    int SavePPM(const char *filename);
};

#endif

