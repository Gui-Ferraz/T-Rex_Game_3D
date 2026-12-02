#include "graphics/ZBuffer.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

ZBuffer::ZBuffer(int width, int height)
    : width(width), height(height), depths(width* height)
{
    if (width <= 0 || height <= 0)
        throw std::invalid_argument("Invalid ZBuffer dimensions");

    clear();
}

int ZBuffer::getWidth() const
{
    return width;
}

int ZBuffer::getHeight() const
{
    return height;
}

float ZBuffer::getDepth(int x, int y) const
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        throw std::out_of_range("Depth coordinates out of bounds");

    return depths[y * width + x];
}

void ZBuffer::clear()
{
    std::fill(
        depths.begin(), 
        depths.end(),
        std::numeric_limits<float>::infinity()
    );
}

bool ZBuffer::testAndSet(int x, int y, float depth)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return false;

    unsigned int index = y * width + x;
    if (depth < depths[index])
    {
        depths[index] = depth;
        return true;
    }

    return false;
}
