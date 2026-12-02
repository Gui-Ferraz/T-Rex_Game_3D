#include "graphics/Transform.hpp"

Transform::Transform()
    : position(0, 0, 0),
    rotation(0, 0, 0),
    scale(1, 1, 1)
{}

Matrix4 Transform::getMatrix() const
{
    Matrix4 translation = Matrix4::translation(
        position.x, position.y, position.z
    );

    Matrix4 rotationX = Matrix4::rotationX(rotation.x);
    Matrix4 rotationY = Matrix4::rotationY(rotation.y);
    Matrix4 rotationZ = Matrix4::rotationZ(rotation.z);

    Matrix4 scaling = Matrix4::scale(
        scale.x, scale.y, scale.z
    );

    return translation * rotationZ * rotationY * rotationX * scaling;
}