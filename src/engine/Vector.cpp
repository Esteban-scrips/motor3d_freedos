#include "Vector.h"
#include <math.h>

Vector3::Vector3()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
}

Vector3::Vector3(float px, float py, float pz)
{
    x = px;
    y = py;
    z = pz;
}

Vector3 Vector3::operator+(const Vector3 &v) const
{
    return Vector3(x + v.x, y + v.y, z + v.z);
}

Vector3 Vector3::operator-(const Vector3 &v) const
{
    return Vector3(x - v.x, y - v.y, z - v.z);
}

Vector3 Vector3::operator*(float s) const
{
    return Vector3(x * s, y * s, z * s);
}

float Vector3::Dot(const Vector3 &v) const
{
    return x * v.x + y * v.y + z * v.z;
}

Vector3 Vector3::Cross(const Vector3 &v) const
{
    return Vector3(
        y * v.z - z * v.y,
        z * v.x - x * v.z,
        x * v.y - y * v.x
    );
}

float Vector3::Length() const
{
    return (float)sqrt(
        x * x + y * y + z * z
    );
}

Vector3 Vector3::Normalize() const
{
    float length = Length();

    if (length <= 0.00001f)
        return Vector3(0.0f, 0.0f, 0.0f);

    return Vector3(
        x / length,
        y / length,
        z / length
    );
}
