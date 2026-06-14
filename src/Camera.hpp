#pragma once

#include "Input.hpp"
#include "Math.hpp"
#include "Ray.hpp"

namespace renderer {

class Camera {
public:
    void reset();
    void update(const Input& input, float deltaSeconds);

    Mat4 viewMatrix() const;
    Ray forwardRay() const;

private:
    Vec3 forward() const;

    Vec3 position_ = {0.0f, 0.0f, 5.0f};
    float yaw_ = -Pi * 0.5f;
    float pitch_ = 0.0f;
};

} // namespace renderer
