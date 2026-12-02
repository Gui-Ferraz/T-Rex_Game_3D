#include "graphics/Camera.hpp"

#include <cmath>

Camera::Camera()
    : position(0.0f, 5.0f, 15.0f),
      target(0.0f, -1.0f, 0.0f),
      viewup(0.0f, 1.0f, 0.0f),
      left(-10.0f),
      right(10.0f),
      bottom(-5.0f),
      top(5.0f),
      nearPlane(0.1f),
      farPlane(100.0f)
{}

Camera::Camera(const Vector3& position, const Vector3& target, const Vector3& viewup,
    const float left, const float right, const float bottom, const float top,
    const float nearPlane, const float farPlane
) : position(position), target(target), viewup(viewup),
    left(left), right(right), bottom(bottom), top(top),
    nearPlane(nearPlane), farPlane(farPlane)
{}

Matrix4 Camera::getMatrixA() const
{
    return Matrix4::translation(-position.x, -position.y, -position.z);
}

Matrix4 Camera::getMatrixB() const
{
    Vector3 forward = (target - position).normalized();
    Vector3 right = forward.cross(viewup).normalized();
    Vector3 cameraUp = right.cross(forward);

    Matrix4 B = Matrix4::identity();

    B.m[0][0] = right.x;
    B.m[0][1] = right.y;
    B.m[0][2] = right.z;

    B.m[1][0] = cameraUp.x;
    B.m[1][1] = cameraUp.y;
    B.m[1][2] = cameraUp.z;

    B.m[2][0] = forward.x;
    B.m[2][1] = forward.y;
    B.m[2][2] = forward.z;

    return B;
}

Matrix4 Camera::getOrthographicMatrix() const
{
    float centerU = (left + right) / 2.0f;
    float centerV = (bottom + top) / 2.0f;

    float halfU = (right - left) / 2.0f;
    float halfV = (top - bottom) / 2.0f;

    Matrix4 translation = Matrix4::translation(-centerU, -centerV, -nearPlane);

    Matrix4 scaling = Matrix4::scale(
        1.0f / halfU,
        1.0f / halfV,
        1.0f / (farPlane - nearPlane)
    );

    return scaling * translation;
}

Matrix4 Camera::getViewNormalizationMatrix() const
{
    return getOrthographicMatrix() * getMatrixB() * getMatrixA();
}