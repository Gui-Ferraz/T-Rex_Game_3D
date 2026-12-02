#include "math/Matrix4.hpp"
#include "math/Vector3.hpp"

class Camera
{
public:
    Vector3 position;   // VRP
    Vector3 target;     // focus point | Look-at point
    Vector3 viewup;
    float left;
    float right;
    float bottom;
    float top;
    float nearPlane;
    float farPlane;

    Camera();
    Camera(const Vector3& position, const Vector3& target, const Vector3& viewup,
        const float left, const float right, const float bottom, const float top,
        const float nearPlane, const float farPlane
    );

    Matrix4 getMatrixA() const;
    Matrix4 getMatrixB() const;
    Matrix4 getOrthographicMatrix() const;  // Ortographic Normalization
    Matrix4 getViewNormalizationMatrix() const;
};