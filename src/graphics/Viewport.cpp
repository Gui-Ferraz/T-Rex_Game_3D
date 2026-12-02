#include "graphics/Viewport.hpp"

#include <cmath>
#include <stdexcept>

Viewport::Viewport(int width, int height) : width(width), height(height)
{
    if (width < 2 || height < 2)
        throw std::invalid_argument("Viewport dimensions must be at least 2x2.");
}

Matrix4 Viewport::getMatrixJ() const
{
    Matrix4 J = Matrix4::identity();
    J.m[1][1] = -1.0f;

    return J;
}

Matrix4 Viewport::getMatrixK() const
{
    Matrix4 scaling = Matrix4::scale(0.5f, 0.5f, 1.0f);
    Matrix4 translation = Matrix4::translation(0.5f, 0.5f, 0.0f);

    return translation * scaling;
}

Matrix4 Viewport::getMatrixL() const
{
    return Matrix4::scale(
        static_cast<float>(width - 1),
        static_cast<float>(height - 1),
        1.0f
    );
}

Matrix4 Viewport::getMatrixM() const
{
    return Matrix4::translation(0.5f, 0.5f, 0.0f);
}

Matrix4 Viewport::getMatrix() const
{
    return getMatrixM() * getMatrixL() * getMatrixK() * getMatrixJ();
}

Vector4 Viewport::toScreen(const Vector4& ndc) const
{
    Vector4 result = getMatrix() * ndc;

    result.x = std::floor(result.x);
    result.y = std::floor(result.y);

    return result;
}