#include "game/ObstacleManager.hpp"

#include "game/Collision.hpp"
#include "game/Player.hpp"

#include <algorithm>
#include <cmath>

ObstacleManager::ObstacleManager()
    : spawnInterval(2.0f),
    spawnTimer(0.0f),
    ObstacleSpeed(6.0f)
{}

void ObstacleManager::update(float deltaTime)
{
    spawnTimer += deltaTime;

    if (spawnTimer >= spawnInterval)
    {
        Obstacle obstacle;
        obstacle.speed = ObstacleSpeed;

        obstacles.push_back(obstacle);

        spawnTimer -= spawnInterval;
    }

    for (Obstacle& obstacle : obstacles)
        obstacle.update(deltaTime);

    obstacles.erase(
        std::remove_if(obstacles.begin(), obstacles.end(),
            [](const Obstacle& obstacle)
            {
                return obstacle.transform.position.x < -10.0f;
            }),
            obstacles.end()
    );
}

void ObstacleManager::reset()
{
    obstacles.clear();
    spawnTimer = 0.0f;
}

bool ObstacleManager::checkCollision(const Player& player) const
{
    Vector3 boxCenter = player.transform.position;

    Vector3 boxHalfExtents(
        std::abs(player.transform.scale.x) * 0.5f,
        std::abs(player.transform.scale.y) * 0.5f,
        std::abs(player.transform.scale.z) * 0.5f
    );

    for (const Obstacle& obstacle : obstacles)
    {
        float localRadius = 0.0f;

        for (const Vector3& vertex : obstacle.mesh.vertices)
            localRadius = std::max(localRadius, vertex.length());

        float scale = std::max({
            std::abs(obstacle.transform.scale.x),
            std::abs(obstacle.transform.scale.y),
            std::abs(obstacle.transform.scale.z)
        });

        float worldRadius = localRadius * scale;

        if (intersectsSphereAABB(obstacle.transform.position,
            worldRadius, boxCenter, boxHalfExtents))
        {
            return true;
        }
    }

    return false;
}