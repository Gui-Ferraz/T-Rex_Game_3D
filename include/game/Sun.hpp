#pragma once

#include "graphics/Material.hpp"
#include "graphics/Mesh.hpp"
#include "graphics/Transform.hpp"

class Sun
{
public:
    Mesh mesh;
    Transform transform;

    float speed;
    float leftLimit;
    float rightStart;

    Sun();

    void update(float deltaTime);
    void reset();
};