#pragma once

#include "graphics/Material.hpp"
#include "graphics/Mesh.hpp"
#include "graphics/Transform.hpp"

class Obstacle
{
public:
    Mesh mesh;
    Transform transform;
    Material material;

    float radius;
    float speed;
    float rotationSpeedFactor;

    Obstacle();

    void update(float deltaTime);
};