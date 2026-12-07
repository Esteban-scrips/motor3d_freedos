#ifndef VIDEO_H
#define VIDEO_H

class Video
{
public:
    static int Init();
    static void Shutdown();

    static int Present(const unsigned char *framebuffer);

    static void SetPalette(const unsigned char *palette);

private:
    Video();
};

#endif

