#pragma once

#include "math/Matrix4.hpp"
#include "math/Vector3.hpp"

class Transform
{
public:
    Vector3 position;
    Vector3 rotation;
    Vector3 scale;

    Transform();

    Matrix4 getMatrix() const;
};