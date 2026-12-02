#pragma once

#include "graphics/Light.hpp"

#include <vector>

struct Scene
{
    Color ambientLight;
    std::vector<Light> lights;

    Scene();
};