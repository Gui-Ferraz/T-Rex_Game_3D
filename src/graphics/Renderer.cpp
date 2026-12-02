#include "graphics/Renderer.hpp"

#include "graphics/Lighting.hpp"
#include "graphics/Rasterizer.hpp"

#include <stdexcept>

void Renderer::renderMesh(
    Framebuffer& framebuffer, ZBuffer& zbuffer,
    const Mesh& mesh, const Transform& transform,
    const Material& material, const Camera& camera,
    const Viewport& viewport, const Scene& scene
) {
    Matrix4 modelMatrix = transform.getMatrix();
    Matrix4 viewMatrix = camera.getViewNormalizationMatrix();
    Matrix4 viewportMatrix = viewport.getMatrix();

    Matrix4 mvp = viewportMatrix * viewMatrix * modelMatrix;

    std::vector<Vector3> wordlVertices;
    std::vector<Vector4> screenVertices;

    wordlVertices.reserve(mesh.vertices.size());
    screenVertices.reserve(mesh.vertices.size());

    for (const Vector3& vertex : mesh.vertices)
    {
        Vector4 localPosition(vertex.x, vertex.y, vertex.z, 1.0f);

        Vector4 worldPosition = modelMatrix * localPosition;
        Vector4 screenPosition = mvp * localPosition;

        wordlVertices.emplace_back(
            worldPosition.x,
            worldPosition.y,
            worldPosition.z
        );

        screenVertices.push_back(screenPosition);
    }

    // Rasterize triangles
    for (const Triangle& triangle : mesh.triangles)
    {
        if (triangle.v0 < 0 || triangle.v1 < 0 || triangle.v2 < 0 ||
            triangle.v0 >= static_cast<int>(mesh.vertices.size()) ||
            triangle.v1 >= static_cast<int>(mesh.vertices.size()) ||
            triangle.v2 >= static_cast<int>(mesh.vertices.size()))
        {
            throw std::out_of_range("Invalid triangle vertex index");
        }

        const Vector3& p0 = wordlVertices[triangle.v0];
        const Vector3& p1 = wordlVertices[triangle.v1];
        const Vector3& p2 = wordlVertices[triangle.v2];

        Vector3 normal = (p1 - p0).cross(p2 - p0).normalized();
        Vector3 center = (p0 + p1 + p2) / 3.0f;

        Color color = Lighting::calculateFlatShading(
            normal, center, camera.position,
            material, scene
        );

        Rasterizer::drawTriangle(
            framebuffer, zbuffer,
            screenVertices[triangle.v0],
            screenVertices[triangle.v1],
            screenVertices[triangle.v2],
            color
        );

    }
}

void Renderer::renderMesh(
    Framebuffer& framebuffer, ZBuffer& zbuffer,
    const Mesh& mesh, const Transform& transform,
    const Camera& camera, const Viewport& viewport
) {
    Matrix4 modelMatrix = transform.getMatrix();
    Matrix4 viewMatrix = camera.getViewNormalizationMatrix();
    Matrix4 viewportMatrix = viewport.getMatrix();

    Matrix4 mvp = viewportMatrix * viewMatrix * modelMatrix;

    std::vector<Vector3> wordlVertices;
    std::vector<Vector4> screenVertices;

    wordlVertices.reserve(mesh.vertices.size());
    screenVertices.reserve(mesh.vertices.size());

    for (const Vector3& vertex : mesh.vertices)
    {
        Vector4 localPosition(vertex.x, vertex.y, vertex.z, 1.0f);

        Vector4 worldPosition = modelMatrix * localPosition;
        Vector4 screenPosition = mvp * localPosition;

        wordlVertices.emplace_back(
            worldPosition.x,
            worldPosition.y,
            worldPosition.z
        );

        screenVertices.push_back(screenPosition);
    }

    // Rasterize triangles
    for (const Triangle& triangle : mesh.triangles)
    {
        if (triangle.v0 < 0 || triangle.v1 < 0 || triangle.v2 < 0 ||
            triangle.v0 >= static_cast<int>(mesh.vertices.size()) ||
            triangle.v1 >= static_cast<int>(mesh.vertices.size()) ||
            triangle.v2 >= static_cast<int>(mesh.vertices.size()))
        {
            throw std::out_of_range("Invalid triangle vertex index");
        }

        const Vector3& p0 = wordlVertices[triangle.v0];
        const Vector3& p1 = wordlVertices[triangle.v1];
        const Vector3& p2 = wordlVertices[triangle.v2];

        Vector3 normal = (p1 - p0).cross(p2 - p0).normalized();
        Vector3 center = (p0 + p1 + p2) / 3.0f;

        Rasterizer::drawTriangle(
            framebuffer, zbuffer,
            screenVertices[triangle.v0],
            screenVertices[triangle.v1],
            screenVertices[triangle.v2],
            mesh.color
        );

    }
}