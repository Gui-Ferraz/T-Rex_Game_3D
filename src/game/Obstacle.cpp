#include "game/Obstacle.hpp"

#include "graphics/MeshFactory.hpp"

Obstacle::Obstacle() : radius(0.5f), speed(5.0f), rotationSpeedFactor(0.25f)
{
    mesh = createSphereMesh(radius, 12.0f, 6.0f);

    transform.position = Vector3(10.0f, -2.0f, 0.0f);
    transform.scale = Vector3(1.0f, 1.0f, 1.0f);

    material.ambient = Vector3(0.2f, 0.2f, 0.2f);
    material.diffuse = Vector3(0.2f, 0.7f, 0.2f);
    material.specular = Vector3(0.1f, 0.1f, 0.1f);
    material.shininess = 8.0f;
}

void Obstacle::update(float deltaTime)
{
    //transform.position.x -= speed * deltaTime;
    float distance = speed * deltaTime;

    transform.position.x -= distance;

    // Sphere rolling
    float effectiveRadius = radius * transform.scale.x;
    transform.rotation.z += (distance / effectiveRadius) * rotationSpeedFactor;
}