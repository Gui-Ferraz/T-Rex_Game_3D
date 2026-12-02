#pragma once

#include "graphics/Material.hpp"
#include "graphics/Mesh.hpp"
#include "graphics/Transform.hpp"

class Player
{
public:
    Mesh mesh;
    Transform transform;
    Material material;

    float verticalVelocity;
    bool isJumping;

    Player();

    void jump();
    void update(float deltaTime);
    void reset();
};