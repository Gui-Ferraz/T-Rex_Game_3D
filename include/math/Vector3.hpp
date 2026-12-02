// 3D Vector

#pragma once

struct Vector3
{
    float x;
    float y;
    float z;

    Vector3();
    Vector3(float x, float y, float z);

    // Arithmetic operations
    Vector3 operator+(const Vector3& other) const;
    Vector3 operator-(const Vector3& other) const;
    Vector3 operator*(const Vector3& other) const;  // Hadamard product
    Vector3 operator*(float scalar) const;
    Vector3 operator/(float scalar) const;

    // Geometric operations
    float dot(const Vector3& other) const;
    Vector3 cross(const Vector3& other) const;
    float length() const;
    Vector3 normalized() const;
};