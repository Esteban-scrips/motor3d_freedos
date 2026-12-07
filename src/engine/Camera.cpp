
#include "Camera.h"
#include <math.h>

Camera::Camera()
{
    position = Vector3(0.0f, 0.0f, 0.0f);

    yaw = 0.0f;
    pitch = 0.0f;

    cosYaw = 1.0f;
    sinYaw = 0.0f;

    cosPitch = 1.0f;
    sinPitch = 0.0f;

    fov = 160.0f;
    nearPlane = 0.1f;
}

void Camera::SetPosition(float x, float y, float z)
{
    position = Vector3(x, y, z);
}

void Camera::SetRotation(float y, float p)
{
    if (yaw != y)
    {
        yaw = y;

        cosYaw = (float)cos(yaw);
        sinYaw = (float)sin(yaw);
    }

    if (pitch != p)
    {
        pitch = p;

        cosPitch = (float)cos(pitch);
        sinPitch = (float)sin(pitch);
    }
}

Vector3 Camera::GetPosition() const
{
    return position;
}



int Camera::Project(
    const Vector3 &world,
    int screenWidth,
    int screenHeight,
    int &screenX,
    int &screenY,
    float &depth
) const
{
    Vector3 point;

    point = WorldToCamera(world);

    return ProjectCamera(
        point,
        screenWidth,
        screenHeight,
        screenX,
        screenY,
        depth
    );
}
Vector3 Camera::WorldToCamera(const Vector3 &world) const
{
    float dx, dy, dz;
    float cameraX, cameraY, cameraZ;

    dx = world.x - position.x;
    dy = world.y - position.y;
    dz = world.z - position.z;

    cameraX = dx * cosYaw - dz * sinYaw;
    cameraZ = dx * sinYaw + dz * cosYaw;

    cameraY = dy * cosPitch - cameraZ * sinPitch;
    cameraZ = dy * sinPitch + cameraZ * cosPitch;

    return Vector3(cameraX, cameraY, cameraZ);
}

int Camera::ProjectCamera(
    const Vector3 &point,
    int screenWidth,
    int screenHeight,
    int &screenX,
    int &screenY,
    float &depth

) const
{
    float scale;
    float projectedX;
	float projectedY;

    depth = point.z;

    if (point.z <= nearPlane)
        return 0;

    scale = fov / point.z;



	projectedX = point.x * scale;
	projectedY = point.y * scale;

	if (projectedX >= 0.0f)
	    screenX = screenWidth / 2 + (int)(projectedX + 0.5f);
	else
	    screenX = screenWidth / 2 - (int)(-projectedX + 0.5f);

	if (projectedY >= 0.0f)
	    screenY = screenHeight / 2 - (int)(projectedY + 0.5f);
	else
	    screenY = screenHeight / 2 + (int)(-projectedY + 0.5f);

    return 1;
}

float Camera::GetNearPlane() const
{
    return nearPlane;
}
