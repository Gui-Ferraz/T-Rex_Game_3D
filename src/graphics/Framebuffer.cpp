#include "graphics/Framebuffer.hpp"

#include <algorithm>
#include <stdexcept>

Framebuffer::Framebuffer(int width, int height)
    : width(width), height(height), pixels(width* height)
{
    if (width <= 0 || height <= 0)
        throw std::invalid_argument("Invalid ZBuffer dimensions");
}

int Framebuffer::getWidth() const
{
    return width;
}

int Framebuffer::getHeight() const
{
    return height;
}

const std::vector<Color>& Framebuffer::getPixels() const
{
    return pixels;
}

const std::uint8_t* Framebuffer::rawPixels() const
{
    return reinterpret_cast<const std::uint8_t*>(pixels.data());
}

Color Framebuffer::getPixel(int x, int y) const
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        throw std::out_of_range("Pixel coordinates out of bounds");
    
    return pixels[y * width + x];
}

void Framebuffer::clear(const Color& color)
{
    std::fill(pixels.begin(), pixels.end(), color);
}

void Framebuffer::clearGradient(const Color& topColor, const Color& bottomColor)
{
    for (int y = 0; y < height; ++y)
    {
        float t = static_cast<float>(y) / (height - 1);

        Color color(
            static_cast<uint8_t>(topColor.r + (bottomColor.r - topColor.r) * t),
            static_cast<uint8_t>(topColor.g + (bottomColor.g - topColor.g) * t),
            static_cast<uint8_t>(topColor.b + (bottomColor.b - topColor.b) * t),
            255
        );

        for (int x = 0; x < width; ++x)
            setPixel(x, y, color);
    }
}

void Framebuffer::setPixel(int x, int y, const Color& color)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return;

    pixels[y * width + x] = color;
}