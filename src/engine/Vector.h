#ifndef VECTOR_H
#define VECTOR_H

struct Vector3
{
    float x;
    float y;
    float z;

    Vector3();
    Vector3(float px, float py, float pz);

    Vector3 operator+(const Vector3 &v) const;
    Vector3 operator-(const Vector3 &v) const;
    Vector3 operator*(float s) const;

    float Dot(const Vector3 &v) const;
    Vector3 Cross(const Vector3 &v) const;

    float Length() const;
    Vector3 Normalize() const;
};

#endif
