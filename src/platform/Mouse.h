#ifndef MOUSE_H
#define MOUSE_H

class Mouse
{
public:
    static int Init();
    static void Shutdown();

    static void Read(
        int &deltaX,
        int &deltaY,
        int &buttons
    );

private:
    Mouse();
};

#endif
