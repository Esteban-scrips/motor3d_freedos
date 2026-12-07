#ifndef CAMERA_H
#define CAMERA_H

#include "Vector.h"

class Camera
{
private:
    Vector3 position;

    float yaw;
    float pitch;

    float cosYaw;
    float sinYaw;
    float cosPitch;
    float sinPitch;

    float fov;
    float nearPlane;

public:
    Camera();
	float GetNearPlane() const;
    void SetPosition(float x, float y, float z);
    void SetRotation(float y, float p);

    Vector3 GetPosition() const;

    Vector3 WorldToCamera(const Vector3 &world) const;

    int ProjectCamera(
        const Vector3 &point,
        int screenWidth,
        int screenHeight,
        int &screenX,
        int &screenY,
        float &depth
    ) const;

    int Project(
        const Vector3 &world,
        int screenWidth,
        int screenHeight,
        int &screenX,
        int &screenY,
        float &depth
    ) const;
};

#endif
