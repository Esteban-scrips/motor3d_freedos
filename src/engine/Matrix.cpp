#include "Matrix.h"
#include <math.h>

Matrix4::Matrix4()
{
    Identity();
}

void Matrix4::Identity()
{
    int i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            m[i][j] = (i == j) ? 1.0f : 0.0f;
}

void Matrix4::Translate(float x, float y, float z)
{
    Identity();

    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = z;
}

void Matrix4::RotateX(float angle)
{
    float c = (float)cos(angle);
    float s = (float)sin(angle);

    Identity();

    m[1][1] = c;
    m[1][2] = -s;
    m[2][1] = s;
    m[2][2] = c;
}

void Matrix4::RotateY(float angle)
{
    float c = (float)cos(angle);
    float s = (float)sin(angle);

    Identity();

    m[0][0] = c;
    m[0][2] = s;
    m[2][0] = -s;
    m[2][2] = c;
}

void Matrix4::RotateZ(float angle)
{
    float c = (float)cos(angle);
    float s = (float)sin(angle);

    Identity();

    m[0][0] = c;
    m[0][1] = -s;
    m[1][0] = s;
    m[1][1] = c;
}

Vector3 Matrix4::Transform(const Vector3 &v) const
{
    float x, y, z, w;

    x = m[0][0] * v.x + m[0][1] * v.y +
        m[0][2] * v.z + m[0][3];

    y = m[1][0] * v.x + m[1][1] * v.y +
        m[1][2] * v.z + m[1][3];

    z = m[2][0] * v.x + m[2][1] * v.y +
        m[2][2] * v.z + m[2][3];

    w = m[3][0] * v.x + m[3][1] * v.y +
        m[3][2] * v.z + m[3][3];

    if (w != 0.0f && w != 1.0f)
    {
        x /= w;
        y /= w;
        z /= w;
    }

    return Vector3(x, y, z);
}

Matrix4 Matrix4::operator*(const Matrix4 &other) const
{
    Matrix4 result;
    int i, j, k;

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            result.m[i][j] = 0.0f;

            for (k = 0; k < 4; k++)
            {
                result.m[i][j] +=
                    m[i][k] * other.m[k][j];
            }
        }
    }

    return result;
}
