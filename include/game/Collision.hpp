#pragma once

#include "math/Vector3.hpp"

bool intersectsSphereAABB(
    const Vector3& sphereCenter,
    float sphereRadius,
    const Vector3& boxCenter,
    const Vector3& boxHalfExtents
);