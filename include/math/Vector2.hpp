// 2D Vector

#pragma once

struct Vector2 
{
    float x;
    float y;

    Vector2();
    Vector2(float x, float y);

    // Arithmetic operations
    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator*(float scalar) const;
    Vector2 operator/(float scalar) const;

    // Geometric operations
    float dot(const Vector2& other) const;
    float length() const;
    Vector2 normalized() const;
};