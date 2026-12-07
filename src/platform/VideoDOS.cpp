
#include "Video.h"

#include <i86.h>
#include <string.h>
#include <conio.h>

#define VGA_WIDTH       320
#define VGA_HEIGHT      200
#define VGA_MEMORY_SIZE 0x10000UL
#define VGA_PHYSICAL    0x000A0000UL

static volatile unsigned char *VideoMemory = 0;
static unsigned long VideoLinearAddress = 0;
static int VideoActive = 0;

// Cambia el modo de video mediante BIOS.
static int SetVideoMode(unsigned char mode)
{
    union REGS input;
    union REGS output;

    memset(&input, 0, sizeof(input));
    memset(&output, 0, sizeof(output));

    input.w.ax = mode;

    int386(0x10, &input, &output);

    return 1;
}

// Mapea memoria física mediante DPMI.
static int MapVideoMemory(void)
{
    union REGS input;
    union REGS output;

    memset(&input, 0, sizeof(input));
    memset(&output, 0, sizeof(output));

    input.w.ax = 0x0800;

    // Dirección física A0000h:
    // BX:CX = 000A:0000

    input.w.bx = 0x000A;
    input.w.cx = 0x0000;

    // Tamaño: 10000h (64 KB)
    // SI:DI = 0001:0000

    input.w.si = 0x0001;
    input.w.di = 0x0000;

    int386(0x31, &input, &output);

    // Comprobar Carry Flag.
    if (output.x.cflag & 1)
        return 0;

    VideoLinearAddress =
        ((unsigned long)output.w.bx << 16) |
        (unsigned long)output.w.cx;

    if (VideoLinearAddress == 0)
        return 0;

    VideoMemory =
        (volatile unsigned char *)VideoLinearAddress;

    return 1;
}

static void UnmapVideoMemory(void)
{
    union REGS input;
    union REGS output;

    if (VideoLinearAddress == 0)
        return;

    memset(&input, 0, sizeof(input));
    memset(&output, 0, sizeof(output));

    input.w.ax = 0x0801;

    input.w.bx =
        (unsigned int)(VideoLinearAddress >> 16);

    input.w.cx =
        (unsigned int)(VideoLinearAddress & 0xFFFF);

    int386(0x31, &input, &output);

    VideoMemory = 0;
    VideoLinearAddress = 0;
}

int Video::Init()
{
    if (VideoActive)
        return 1;

    if (!MapVideoMemory())
        return 0;

    // VGA 320x200, 256 colores.
    SetVideoMode(0x13);

    VideoActive = 1;

    return 1;
}

void Video::Shutdown()
{
    if (!VideoActive)
        return;

    // Restaurar modo texto.
    SetVideoMode(0x03);

    VideoActive = 0;

    UnmapVideoMemory();
}

int Video::Present(const unsigned char *framebuffer)
{
    int x, y;
    int srcX, srcY;
    unsigned long dstIndex;
    unsigned long srcIndex;

    if (!VideoActive || VideoMemory == 0)
        return 0;

    if (framebuffer == 0)
        return 0;

    for (y = 0; y < VGA_HEIGHT; y++)
    {
        srcY = y * 125 / VGA_HEIGHT;

        for (x = 0; x < VGA_WIDTH; x++)
        {
            srcX = x * 200 / VGA_WIDTH;

            dstIndex = (unsigned long)y * VGA_WIDTH + x;
            srcIndex = (unsigned long)srcY * 200 + srcX;

            VideoMemory[dstIndex] = framebuffer[srcIndex];
        }
    }

    return 1;
}

void Video::SetPalette(const unsigned char *palette)
{
    int i;

    if (!VideoActive || !palette)
        return;

    /* Seleccionar el primer registro del DAC VGA. */
    outp(0x3C8, 0);

    for (i = 0; i < 768; i++)
    {
        /* VGA DAC utiliza canales de 6 bits. */
        outp(0x3C9, palette[i] >> 2);
    }
}
