#include "math/Vector2.hpp"

#include <cmath>
#include <stdexcept>

Vector2::Vector2() : x(0.0f), y(0.0f) {}
Vector2::Vector2(float x, float y) : x(x), y(y) {}

Vector2 Vector2::operator+(const Vector2& other) const
{
    return Vector2(x + other.x, y + other.y);
}

Vector2 Vector2::operator-(const Vector2& other) const
{
    return Vector2(x - other.x, y - other.y);
}

Vector2 Vector2::operator*(float scalar) const
{
    return Vector2(x * scalar, y * scalar);
}

Vector2 Vector2::operator/(float scalar) const
{
    if (scalar == 0.0f) throw std::domain_error("Division by zero");

    return Vector2(x / scalar, y / scalar);
}

float Vector2::dot(const Vector2& other) const
{
    return x * other.x + y * other.y;
}

float Vector2::length() const
{
    return std::sqrt(x * x + y * y);
}

Vector2 Vector2::normalized() const
{
    float magnitude = length();
    if (magnitude == 0.0f) throw std::domain_error("Cannot normalize zero vector");

    return *this / magnitude;
}