#pragma once

#include "graphics/Color.hpp"
#include "math/Vector3.hpp"

struct Light
{
    Vector3 position;
    Color color;

    Light();
};
