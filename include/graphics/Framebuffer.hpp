#pragma once

#include "graphics/Color.hpp"

#include <vector>

class Framebuffer
{
private:
    int width;
    int height;
    std::vector<Color> pixels;

public:
    Framebuffer(int width, int height);

    int getWidth() const;
    int getHeight() const;
    const std::vector<Color>& getPixels() const;
    const std::uint8_t* rawPixels() const;
    Color getPixel(int x, int y) const;

    void clear(const Color& color);
    void clearGradient(const Color& topColor, const Color& bottomColor);
    void setPixel(int x, int y, const Color& color);
};