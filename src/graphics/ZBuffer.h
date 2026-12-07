#ifndef ZBUFFER_H
#define ZBUFFER_H

class ZBuffer
{
private:
    int width;
    int height;
    float *depth;

public:

    ZBuffer(int w, int h);
    ~ZBuffer();

    int IsValid() const;

    void Clear(float value);

    float Get(int x, int y);

    int TestAndSet(int x, int y, float z);

	float *GetBuffer();
};

#endif
