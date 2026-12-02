#include "graphics/Lighting.hpp"

#include <algorithm>
#include <cmath>

static Vector3 colorToVector3(const Color& color) 
{
    constexpr float scale = 1.0f / 255.0f;

    return Vector3(
        color.r * scale,
        color.g * scale,
        color.b * scale
    );
}

static Color vector3ToColor(const Vector3& v)
{
    auto convert = [](float value) -> uint8_t
    {
        value = std::clamp(value, 0.0f, 1.0f);
        return static_cast<uint8_t>(std::round(value * 255.0f));
    };

    return Color(convert(v.x), convert(v.y), convert(v.z));
}

Color Lighting::calculateFlatShading(const Vector3& normal,
    const Vector3& surfacePositon, const Vector3& cameraPosition,
    const Material& material, const Scene& scene
) {
    Vector3 N = normal.normalized();
    Vector3 V = (cameraPosition - surfacePositon).normalized();

    // Ambient component
    Vector3 ambient = colorToVector3(scene.ambientLight) * material.ambient;

    Vector3 total = ambient;

    for (const Light& light : scene.lights)
    {
        Vector3 lightColor = colorToVector3(light.color);

        // Diffuse component
        Vector3 L = (light.position - surfacePositon).normalized();
        float diffuseFactor = std::max(N.dot(L), 0.0f);
        Vector3 diffuse = lightColor * material.diffuse * diffuseFactor;

        total = total + diffuse;

        // Specular component
        if (diffuseFactor > 0.0f)
        {
            Vector3 R = N * (2.0f * N.dot(L)) - L;
            R = R.normalized();

            float specularFactor = std::max(R.dot(V), 0.0f);
            specularFactor = std::pow(specularFactor, material.shininess);

            Vector3 specular = lightColor * material.specular * specularFactor;

            total = total + specular;
        }
    }

    return vector3ToColor(total);
}