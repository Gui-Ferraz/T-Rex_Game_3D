#pragma once

#include "math/Vector3.hpp"

struct Material
{
    Vector3 ambient;
    Vector3 diffuse;
    Vector3 specular;
    float shininess;

    Material();
};