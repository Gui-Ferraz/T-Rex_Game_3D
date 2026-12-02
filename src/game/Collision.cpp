#include "game/Collision.hpp"

#include <algorithm>
#include <cmath>

bool intersectsSphereAABB(
    const Vector3& sphereCenter,
    float sphereRadius,
    const Vector3& boxCenter,
    const Vector3& boxHalfExtents
) {
    if (sphereRadius < 0.0f)
        return false;

    // Find the closest point on the AABB to the sphere center
    Vector3 closestPoint(
        std::clamp(sphereCenter.x,
            boxCenter.x - boxHalfExtents.x,
            boxCenter.x + boxHalfExtents.x
        ),
        std::clamp(sphereCenter.y,
            boxCenter.y - boxHalfExtents.y,
            boxCenter.y + boxHalfExtents.y
        ),
        std::clamp(sphereCenter.z,
            boxCenter.z - boxHalfExtents.z,
            boxCenter.z + boxHalfExtents.z
        )
    );

    Vector3 difference = sphereCenter - closestPoint;

    // Using power to avoid square root
    return difference.dot(difference) <= sphereRadius * sphereRadius;
}