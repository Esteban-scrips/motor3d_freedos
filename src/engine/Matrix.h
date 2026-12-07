#ifndef MATRIX_H
#define MATRIX_H

#include "Vector.h"

class Matrix4
{
public:
    float m[4][4];

    Matrix4();

    void Identity();
    void Translate(float x, float y, float z);

    void RotateX(float angle);
    void RotateY(float angle);
    void RotateZ(float angle);

    Vector3 Transform(const Vector3 &v) const;

    Matrix4 operator*(const Matrix4 &other) const;
};

#endif
