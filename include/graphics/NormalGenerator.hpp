#pragma once

#include "graphics/Mesh.hpp"

class NormalGenerator
{
public:
    static std::vector<Vector3> generateSmoothNormals(const Mesh& mesh);    // one normal per vertex
    static std::vector<Vector3> generateFlatNormals(const Mesh& mesh);      // one normal per triangle
};