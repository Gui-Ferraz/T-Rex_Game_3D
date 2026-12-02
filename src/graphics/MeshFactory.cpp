#include "graphics/MeshFactory.hpp"

#include <cmath>
#include <stdexcept>

Mesh createCubeMesh()
{
    Mesh mesh;

    mesh.vertices = {
        // Front (+ Z)
        {-0.5f, -0.5f,  0.5f}, // 0
        { 0.5f, -0.5f,  0.5f}, // 1
        { 0.5f,  0.5f,  0.5f}, // 2
        {-0.5f,  0.5f,  0.5f}, // 3

        // Back (- Z)
        {-0.5f, -0.5f, -0.5f}, // 4
        { 0.5f, -0.5f, -0.5f}, // 5
        { 0.5f,  0.5f, -0.5f}, // 6
        {-0.5f,  0.5f, -0.5f}  // 7
    };

    mesh.triangles = {
        {0, 1, 2}, {0, 2, 3},   // Front
        {5, 4, 7}, {5, 7, 6},   // Back
        {1, 5, 6}, {1, 6, 2},   // Right
        {4, 0, 3}, {4, 3, 7},   // Left
        {3, 2, 6}, {3, 6, 7},   // Top
        {4, 5, 1}, {4, 1, 0}    // Base
    };

    return mesh;
}

Mesh createSphereMesh(float radius, int segments, int rings)
{
    if (radius <= 0.0f)
        throw std::invalid_argument("Radius must be positive");

    if (segments < 3)
        throw std::invalid_argument("Segments must be at least 3");

    if (rings < 2)
        throw std::invalid_argument("Rings must be at least 2");

    constexpr float PI = 3.14159265358979323846f;

    Mesh mesh;

    // North pole
    mesh.vertices.emplace_back(0.0f, radius, 0.0f);

    // Intermediate rings
    for (int j = 1; j < rings; ++j)
    {
        float phi = PI * j / rings;

        float y = radius * std::cos(phi);
        float ringRadius = radius * std::sin(phi);

        for (int i = 0; i < segments; ++i)
        {
            float theta = 2.0f * PI * i / segments;

            float x = ringRadius * std::cos(theta);
            float z = ringRadius * std::sin(theta);

            mesh.vertices.emplace_back(x, y, z);
        }
    }

    // South pole
    int bottomIndex = static_cast<int>(mesh.vertices.size());

    mesh.vertices.emplace_back(0.0f, -radius, 0.0f);

    // Tirangles close to north pole
    for (int i = 0; i < segments; ++i)
    {
        int current = 1 + i;
        int next = 1 + (i + 1) % segments;

        mesh.triangles.push_back({0, next, current});
    }

    // Tirangles in intermediate rings
    for (int j = 0; j < rings - 2; ++j)
    {
        int currentRing = 1 + j * segments;
        int nextRing = currentRing + segments;

        for (int i = 0; i < segments; ++i)
        {
            int next = (i + 1) % segments;

            int a = currentRing + i;
            int b = nextRing + i;
            int c = nextRing + next;
            int d = currentRing + next;

            mesh.triangles.push_back({a, d, b});
            mesh.triangles.push_back({d, c, b});
        }
    }

    // Triangles close to south pole
    int lastRing = 1 + (rings - 2) * segments;

    for (int i = 0; i < segments; ++i)
    {
        int current = lastRing + i;
        int next = lastRing + (i + 1) % segments;

        mesh.triangles.push_back({current, next, bottomIndex});
    }

    return mesh;
}