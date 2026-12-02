// Matrix 4x4

#pragma once

#include "math/Vector4.hpp"

struct Matrix4
{
    float m[4][4];

    Matrix4();

    Matrix4 operator*(const Matrix4& other) const;
    Vector4 operator*(const Vector4& vector) const;

    static Matrix4 identity();
    static Matrix4 translation(float x, float y, float z);
    static Matrix4 scale(float x, float y, float z);
    static Matrix4 rotationX(float radians);
    static Matrix4 rotationY(float radians);
    static Matrix4 rotationZ(float radians);
};