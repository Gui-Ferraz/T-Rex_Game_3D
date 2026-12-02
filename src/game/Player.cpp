#include "game/Player.hpp"

#include "graphics/MeshFactory.hpp"

Player::Player() : verticalVelocity(0.0f), isJumping(false)
{
    mesh = createCubeMesh();

    transform.position = Vector3(-3.0f, -2.0f, 0.0f);
    transform.scale = Vector3(1.0f, 1.0f, 1.0f);
    //transform.rotation.y = 0.785398f;   // 45°

    material.ambient = Vector3(0.2f, 0.2f, 0.2f);
    material.diffuse = Vector3(0.3f, 0.3f, 0.3f);
    material.specular = Vector3(0.1f, 0.1f, 0.1f);
    material.shininess = 8.0f;
}

void Player::jump()
{
    if (!isJumping)
    {
        verticalVelocity = 8.0f;
        isJumping = true;
    }
}

void Player::update(float deltaTime)
{
    if (!isJumping)
        return;
    
    constexpr float gravity = 20.0f;
    constexpr float groundY = -2.0f;

    transform.position.y += verticalVelocity * deltaTime;
    verticalVelocity -= gravity * deltaTime;

    if (transform.position.y <= groundY)
    {
        transform.position.y = groundY;
        verticalVelocity = 0.0f;
        isJumping = false;
    }
}

void Player::reset()
{
    transform.position = Vector3(-3.0f, -2.0f, 0.0f);
    verticalVelocity = 0.0f;
    isJumping = false;
}