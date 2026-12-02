#include "math/Vector4.hpp"

#include <cmath>
#include <stdexcept>

Vector4::Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
Vector4::Vector4(float x, float y, float z, float w)
    : x(x), y(y), z(z), w(w) {}

Vector4 Vector4::operator+(const Vector4& other) const
{
    return Vector4(x + other.x, y + other.y, z + other.z, w + other.w);
}

Vector4 Vector4::operator-(const Vector4& other) const
{
    return Vector4(x - other.x, y - other.y, z - other.z, w - other.w);
}

Vector4 Vector4::operator*(float scalar) const
{
    return Vector4(x * scalar, y * scalar, z * scalar, w * scalar);
}

Vector4 Vector4::operator/(float scalar) const
{
    if (scalar == 0.0f) throw std::domain_error("Division by zero");

    return Vector4(x / scalar, y / scalar, z / scalar, w / scalar);
}

float Vector4::dot(const Vector4& other) const
{
    return x * other.x + y * other.y + z * other.z + w * other.w;
}

float Vector4::length() const
{
    return std::sqrt(x * x + y * y + z * z + w * w);
}

Vector4 Vector4::normalized() const
{
    float magnitude = length();
    if (magnitude == 0.0f) throw std::domain_error("Cannot normalize zero vector");

    return *this / magnitude;
}