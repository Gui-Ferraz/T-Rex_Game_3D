#pragma once

#include <vector>

class ZBuffer
{
private:
    int width;
    int height;
    std::vector<float> depths;

public:
    ZBuffer(int width, int height);

    int getWidth() const;
    int getHeight() const;
    float getDepth(int x, int y) const;

    void clear();
    bool testAndSet(int x, int y, float depth);
};