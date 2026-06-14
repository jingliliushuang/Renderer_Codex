#pragma once

#include <algorithm>
#include <array>
#include <cmath>

namespace renderer {

constexpr float Pi = 3.14159265358979323846f;

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

inline Vec3 operator+(Vec3 a, Vec3 b)
{
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

inline Vec3 operator-(Vec3 a, Vec3 b)
{
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

inline Vec3 operator*(Vec3 v, float scalar)
{
    return {v.x * scalar, v.y * scalar, v.z * scalar};
}

inline Vec3 operator/(Vec3 v, float scalar)
{
    return {v.x / scalar, v.y / scalar, v.z / scalar};
}

inline Vec3& operator+=(Vec3& a, Vec3 b)
{
    a = a + b;
    return a;
}

inline float dot(Vec3 a, Vec3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline Vec3 cross(Vec3 a, Vec3 b)
{
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x,
    };
}

inline float length(Vec3 v)
{
    return std::sqrt(dot(v, v));
}

inline Vec3 normalize(Vec3 v)
{
    const float len = length(v);
    if (len <= 0.00001f) {
        return {};
    }

    return v / len;
}

struct Mat4 {
    std::array<float, 16> value = {};

    static Mat4 identity()
    {
        Mat4 matrix;
        matrix.value[0] = 1.0f;
        matrix.value[5] = 1.0f;
        matrix.value[10] = 1.0f;
        matrix.value[15] = 1.0f;
        return matrix;
    }

    static Mat4 translation(Vec3 offset)
    {
        Mat4 matrix = identity();
        matrix.value[12] = offset.x;
        matrix.value[13] = offset.y;
        matrix.value[14] = offset.z;
        return matrix;
    }

    static Mat4 scale(Vec3 amount)
    {
        Mat4 matrix = identity();
        matrix.value[0] = amount.x;
        matrix.value[5] = amount.y;
        matrix.value[10] = amount.z;
        return matrix;
    }

    static Mat4 perspective(float fovRadians, float aspect, float nearPlane, float farPlane)
    {
        Mat4 matrix;
        const float f = 1.0f / std::tan(fovRadians * 0.5f);
        matrix.value[0] = f / aspect;
        matrix.value[5] = f;
        matrix.value[10] = (farPlane + nearPlane) / (nearPlane - farPlane);
        matrix.value[11] = -1.0f;
        matrix.value[14] = (2.0f * farPlane * nearPlane) / (nearPlane - farPlane);
        return matrix;
    }

    static Mat4 lookAt(Vec3 eye, Vec3 center, Vec3 up)
    {
        const Vec3 forward = normalize(center - eye);
        const Vec3 side = normalize(cross(forward, up));
        const Vec3 cameraUp = cross(side, forward);

        Mat4 matrix = identity();
        matrix.value[0] = side.x;
        matrix.value[4] = side.y;
        matrix.value[8] = side.z;
        matrix.value[1] = cameraUp.x;
        matrix.value[5] = cameraUp.y;
        matrix.value[9] = cameraUp.z;
        matrix.value[2] = -forward.x;
        matrix.value[6] = -forward.y;
        matrix.value[10] = -forward.z;
        matrix.value[12] = -dot(side, eye);
        matrix.value[13] = -dot(cameraUp, eye);
        matrix.value[14] = dot(forward, eye);
        return matrix;
    }

    static Mat4 rotationX(float radians)
    {
        Mat4 matrix = identity();
        const float c = std::cos(radians);
        const float s = std::sin(radians);
        matrix.value[5] = c;
        matrix.value[6] = s;
        matrix.value[9] = -s;
        matrix.value[10] = c;
        return matrix;
    }

    static Mat4 rotationY(float radians)
    {
        Mat4 matrix = identity();
        const float c = std::cos(radians);
        const float s = std::sin(radians);
        matrix.value[0] = c;
        matrix.value[2] = -s;
        matrix.value[8] = s;
        matrix.value[10] = c;
        return matrix;
    }

    static Mat4 rotationZ(float radians)
    {
        Mat4 matrix = identity();
        const float c = std::cos(radians);
        const float s = std::sin(radians);
        matrix.value[0] = c;
        matrix.value[1] = s;
        matrix.value[4] = -s;
        matrix.value[5] = c;
        return matrix;
    }
};

inline Mat4 operator*(const Mat4& a, const Mat4& b)
{
    Mat4 result;
    for (int column = 0; column < 4; ++column) {
        for (int row = 0; row < 4; ++row) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                sum += a.value[k * 4 + row] * b.value[column * 4 + k];
            }
            result.value[column * 4 + row] = sum;
        }
    }
    return result;
}

} // namespace renderer
