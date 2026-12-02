#include "graphics/Rasterizer.hpp"

#include <algorithm>
#include <cmath>

void Rasterizer::drawTriangle(Framebuffer& framebuffer, ZBuffer& zbuffer, 
    const Vector4& v0, const Vector4& v1, const Vector4& v2,
    const Color& color
) {
    int minX = static_cast<int>(std::floor(std::min({v0.x, v1.x, v2.x})));
    int maxX = static_cast<int>(std::ceil(std::max({v0.x, v1.x, v2.x})));

    int minY = static_cast<int>(std::floor(std::min({v0.y, v1.y, v2.y})));
    int maxY = static_cast<int>(std::ceil(std::max({v0.y, v1.y, v2.y})));

    minX = std::max(minX, 0);
    minY = std::max(minY, 0);

    maxX= std::min(maxX, framebuffer.getWidth() - 1);
    maxY = std::min(maxY, framebuffer.getHeight() -1);

    // Triangle area denominator
    // D=(y1 - y2)(x0 - x2) + (x2 - x1)(y0 - y2) [Barycentric coordinates denominator]
    float denominator = (v1.y - v2.y) * (v0.x - v2.x) +
        (v2.x - v1.x) * (v0.y - v2.y);

    // Degenerate triangle - area = 0
    if (std::fabs(denominator) < 0.000001f)
        return;

    for (int y = minY; y <= maxY; ++y)
    {
        for (int x = minX; x <= maxX; ++x)
        {
            // Pixel center
            float px = x + 0.5f;
            float py = y + 0.5f;

            // Barycentric coordinates
            float alpha = ((v1.y - v2.y) * (px - v2.x) +
                (v2.x - v1.x) * (py - v2.y)) / denominator;

            float beta = ((v2.y - v0.y) * (px - v2.x) +
                (v0.x - v2.x) * (py - v2.y)) / denominator;

            float gamma = 1.0f - alpha - beta;

            // If point is inside triangle
            if (alpha >= 0.0f && beta >= 0.0f && gamma >= 0.0f)
            {
                // Depth interpolation
                float depth = alpha * v0.z + beta * v1.z + gamma * v2.z;

                // Depth test
                if(zbuffer.testAndSet(x, y, depth))
                    framebuffer.setPixel(x, y, color);
            }
        }
    }
}