#pragma once

#include "graphics/Material.hpp"
#include "graphics/Scene.hpp"

class Lighting
{
public:
    static Color calculateFlatShading(
        const Vector3& normal,
        const Vector3& surfacePosition,
        const Vector3& cameraPosition,
        const Material& material,
        const Scene& scene
    );
};