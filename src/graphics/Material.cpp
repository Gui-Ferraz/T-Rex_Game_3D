#include "graphics/Material.hpp"

Material::Material()
    : ambient(0.2f, 0.2f, 0.2f),
    diffuse(0.7f, 0.7f, 0.7f),
    specular(0.3f, 0.3f, 0.3f),
    shininess(32.0f)
{}