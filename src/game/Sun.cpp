#include "game/Sun.hpp"

#include "graphics/MeshFactory.hpp"

Sun::Sun() : speed(0.4f), leftLimit(-18.0f), rightStart(12.0f)
{
    mesh = createSphereMesh(0.5f, 16.0f, 8.0f);
    mesh.color = Color(255, 201, 14);

    transform.position = Vector3(10.0f, 4.5f, 4.0f);
    transform.scale = Vector3(1.0f, 1.0f, 1.0f);
}

void Sun::update(float deltaTime)
{
    transform.position.x -= speed * deltaTime;

    if (transform.position.x < leftLimit)
    {
        transform.position.x = rightStart;
    }
}

void Sun::reset()
{
    transform.position = Vector3(10.0f, 4.5f, 4.0f);
}