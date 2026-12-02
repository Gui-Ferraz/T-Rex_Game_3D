#include "math/Matrix4.hpp"

#include <cmath>

Matrix4::Matrix4() {
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
            m[i][j] = 0.0f;
    }
}

Matrix4 Matrix4::operator*(const Matrix4& other) const
{
    Matrix4 result;

    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            for (int k = 0; k < 4; ++k)
            {
                result.m[i][j] += m[i][k] * other.m[k][j];
            }
        }
    }

    return result;
}

Vector4 Matrix4::operator*(const Vector4& vector) const
{
    return Vector4(
        m[0][0] * vector.x + m[0][1] * vector.y +
        m[0][2] * vector.z + m[0][3] * vector.w,

        m[1][0] * vector.x + m[1][1] * vector.y +
        m[1][2] * vector.z + m[1][3] * vector.w,

        m[2][0] * vector.x + m[2][1] * vector.y +
        m[2][2] * vector.z + m[2][3] * vector.w,

        m[3][0] * vector.x + m[3][1] * vector.y +
        m[3][2] * vector.z + m[3][3] * vector.w
    );
}

Matrix4 Matrix4::identity()
{
    Matrix4 matrix;

    for (int i = 0; i < 4; ++i)
        matrix.m[i][i] = 1.0f;

    return matrix;
}

Matrix4 Matrix4::translation(float x, float y, float z)
{
    Matrix4 matrix = identity();

    matrix.m[0][3] = x;
    matrix.m[1][3] = y;
    matrix.m[2][3] = z;

    return matrix;
}

Matrix4 Matrix4::scale(float x, float y, float z)
{
    Matrix4 matrix = identity();

    matrix.m[0][0] = x;
    matrix.m[1][1] = y;
    matrix.m[2][2] = z;

    return matrix;
}

Matrix4 Matrix4::rotationX(float radians)
{
    Matrix4 matrix = identity();

    float c = std::cos(radians);
    float s = std::sin(radians);

    matrix.m[1][1] = c;
    matrix.m[1][2] = -s;
    matrix.m[2][1] = s;
    matrix.m[2][2] = c;

    return matrix;
}

Matrix4 Matrix4::rotationY(float radians)
{
    Matrix4 matrix = identity();

    float c = std::cos(radians);
    float s = std::sin(radians);

    matrix.m[0][0] = c;
    matrix.m[0][2] = s;
    matrix.m[2][0] = -s;
    matrix.m[2][2] = c;

    return matrix;
}

Matrix4 Matrix4::rotationZ(float radians)
{
    Matrix4 matrix = identity();

    float c = std::cos(radians);
    float s = std::sin(radians);

    matrix.m[0][0] = c;
    matrix.m[0][1] = -s;
    matrix.m[1][0] = s;
    matrix.m[1][1] = c;

    return matrix;
}
