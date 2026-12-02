#pragma once

#include <cstdint>

// RGBA -> 4 Bytes
struct Color
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;  // Alpha -> transparency
    
    Color() : r(0), g(0), b(0), a(255) {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255)
        : r(r), g(g), b(b), a(a) {}

    bool operator==(const Color& other) const
    {
        return (r == other.r && g == other.g && b == other.b && a == other.a);
    }
};