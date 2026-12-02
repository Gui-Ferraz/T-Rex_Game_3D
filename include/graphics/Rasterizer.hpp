#pragma once

#include "graphics/Framebuffer.hpp"
#include "graphics/ZBuffer.hpp"
#include "math/Vector4.hpp"

class Rasterizer
{
public:
    static void drawTriangle(
        Framebuffer& framebuffer,
        ZBuffer& znuffer,
        const Vector4& v0,
        const Vector4& v1,
        const Vector4& v2,
        const Color& color
    );
};