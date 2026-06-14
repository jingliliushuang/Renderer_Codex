#include "Camera.hpp"

#include <algorithm>
#include <windows.h>

namespace renderer {

void Camera::reset()
{
    position_ = {0.0f, 0.0f, 5.0f};
    yaw_ = -Pi * 0.5f;
    pitch_ = 0.0f;
}

void Camera::update(const Input& input, float deltaSeconds)
{
    const float turnSpeed = 1.8f;
    if (input.down(VK_LEFT)) {
        yaw_ -= turnSpeed * deltaSeconds;
    }
    if (input.down(VK_RIGHT)) {
        yaw_ += turnSpeed * deltaSeconds;
    }
    if (input.down(VK_UP)) {
        pitch_ += turnSpeed * deltaSeconds;
    }
    if (input.down(VK_DOWN)) {
        pitch_ -= turnSpeed * deltaSeconds;
    }
    pitch_ = std::clamp(pitch_, -1.45f, 1.45f);

    const float moveSpeed = input.down(VK_SHIFT) ? 7.5f : 3.0f;
    const Vec3 forwardVector = forward();
    const Vec3 rightVector = normalize(cross(forwardVector, {0.0f, 1.0f, 0.0f}));
    Vec3 movement = {};

    if (input.down('W')) {
        movement += forwardVector;
    }
    if (input.down('S')) {
        movement += forwardVector * -1.0f;
    }
    if (input.down('D')) {
        movement += rightVector;
    }
    if (input.down('A')) {
        movement += rightVector * -1.0f;
    }
    if (input.down('E')) {
        movement += {0.0f, 1.0f, 0.0f};
    }
    if (input.down('Q')) {
        movement += {0.0f, -1.0f, 0.0f};
    }

    if (length(movement) > 0.00001f) {
        position_ += normalize(movement) * (moveSpeed * deltaSeconds);
    }
}

Mat4 Camera::viewMatrix() const
{
    return Mat4::lookAt(position_, position_ + forward(), {0.0f, 1.0f, 0.0f});
}

Ray Camera::forwardRay() const
{
    return {position_, forward()};
}

Vec3 Camera::forward() const
{
    const float cosPitch = std::cos(pitch_);
    return normalize({
        std::cos(yaw_) * cosPitch,
        std::sin(pitch_),
        std::sin(yaw_) * cosPitch,
    });
}

} // namespace renderer
