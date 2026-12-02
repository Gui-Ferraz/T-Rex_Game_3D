#pragma once

#include "math/Matrix4.hpp"
#include "math/Vector4.hpp"

class Viewport
{
public:
    int width;
    int height;

    Viewport(int width, int height);

    Matrix4 getMatrixJ() const;
    Matrix4 getMatrixK() const;
    Matrix4 getMatrixL() const;
    Matrix4 getMatrixM() const;

    Matrix4 getMatrix() const;
    Vector4 toScreen(const Vector4& ndc) const;
};