#include "Mouse.h"

#include <i86.h>

static int mouseInitialized = 0;

int Mouse::Init()
{
    union REGS in;
    union REGS out;

    in.w.ax = 0x0000;

    int386(0x33, &in, &out);

    // Comprobar si existe un controlador de mouse
    if (out.w.ax != 0xFFFF)
        return 0;

    mouseInitialized = 1;

    // Ocultar cursor del controlador
    in.w.ax = 0x0002;

    int386(0x33, &in, &out);

    return 1;
}

void Mouse::Shutdown()
{
    union REGS in;
    union REGS out;

    if (!mouseInitialized)
        return;

    // Mostrar cursor nuevamente
    in.w.ax = 0x0001;

    int386(0x33, &in, &out);

    mouseInitialized = 0;
}

void Mouse::Read(
    int &deltaX,
    int &deltaY,
    int &buttons
)
{
    union REGS in;
    union REGS out;

    deltaX = 0;
    deltaY = 0;
    buttons = 0;

    if (!mouseInitialized)
        return;

    // Leer movimiento relativo
    in.w.ax = 0x000B;

    int386(0x33, &in, &out);

    deltaX = (short)out.w.cx;
    deltaY = (short)out.w.dx;

    // Leer botones
    in.w.ax = 0x0003;

    int386(0x33, &in, &out);

    buttons = out.w.bx;
}
