#include "graphics/NormalGenerator.hpp"

#include <stdexcept>

std::vector<Vector3> NormalGenerator::generateSmoothNormals(const Mesh& mesh)
{
    std::vector<Vector3> normals(mesh.vertices.size(), Vector3(0.0f, 0.0f, 0.0f));

    for (const auto&triangle : mesh.triangles)
    {
        if (triangle.v0 < 0 || triangle.v1 < 0 || triangle.v2 < 0 ||
            triangle.v0 >= static_cast<int>(mesh.vertices.size()) ||
            triangle.v1 >= static_cast<int>(mesh.vertices.size()) ||
            triangle.v2 >= static_cast<int>(mesh.vertices.size()))
        {
            throw std::out_of_range("Invalid mesh triangle index");
        }

        const Vector3& a = mesh.vertices[triangle.v0];
        const Vector3& b = mesh.vertices[triangle.v1];
        const Vector3& c = mesh.vertices[triangle.v2];

        Vector3 faceNormal = (b - a).cross(c - a);

        if (faceNormal.length() == 0.0f)
            throw std::domain_error("Degenerate triangle");

        normals[triangle.v0] = normals[triangle.v0] + faceNormal;
        normals[triangle.v1] = normals[triangle.v1] + faceNormal;
        normals[triangle.v2] = normals[triangle.v2] + faceNormal;
    }

    for (auto& normal : normals)
    {
        if (normal.length() == 0.0f)
            throw std::domain_error("Vertex without valid normal");

        normal = normal.normalized();
    }

    return normals;
}

std::vector<Vector3> NormalGenerator::generateFlatNormals(const Mesh& mesh)
{
    std::vector<Vector3> normals;
    normals.reserve(mesh.triangles.size());

    for (const auto& triangle : mesh.triangles)
    {
        if (triangle.v0 < 0 || triangle.v1 < 0 || triangle.v2 < 0 ||
            triangle.v0 >= static_cast<int>(mesh.vertices.size()) ||
            triangle.v1 >= static_cast<int>(mesh.vertices.size()) ||
            triangle.v2 >= static_cast<int>(mesh.vertices.size()))
        {
            throw std::out_of_range("Invalid mesh triangle index");
        }

        const Vector3& a = mesh.vertices[triangle.v0];
        const Vector3& b = mesh.vertices[triangle.v1];
        const Vector3& c = mesh.vertices[triangle.v2];

        Vector3 normal = (b - a).cross(c - a);

        if (normal.length() == 0.0f)
            throw std::domain_error("Degenerate triangle");

        normals.push_back(normal.normalized());
    }

    return normals;
}