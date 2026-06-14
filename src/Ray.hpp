#pragma once

#include "Math.hpp"

#include <string>

namespace renderer {

struct Ray {
    Vec3 origin;
    Vec3 direction = {0.0f, 0.0f, -1.0f};

    Vec3 at(float distance) const
    {
        return origin + direction * distance;
    }
};

struct RayHit {
    std::string modelName;
    float distance = 0.0f;
    Vec3 point = {};
    Vec3 normal = {};
};

} // namespace renderer
