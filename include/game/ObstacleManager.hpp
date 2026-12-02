#pragma once

#include "game/Obstacle.hpp"

#include <vector>

class Player;   // forward declaration

class ObstacleManager
{
public:
    std::vector<Obstacle> obstacles;

    float spawnInterval;
    float spawnTimer;
    float ObstacleSpeed;

    ObstacleManager();

    void update(float deltaTime);
    void reset();

    bool checkCollision(const Player& player) const;
};