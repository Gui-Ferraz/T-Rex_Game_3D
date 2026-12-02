#pragma once

#include "graphics/Color.hpp"
#include "math/Vector3.hpp"

#include <vector>

struct Triangle
{
    int v0, v1, v2;
};

class Mesh
{
public:
    std::vector<Vector3> vertices;
    std::vector<Triangle> triangles;
    Color color;
};