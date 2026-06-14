#pragma once

#include "Mesh.hpp"

#include <memory>
#include <string>

namespace renderer {

struct Material {
    Vec3 tint = {1.0f, 1.0f, 1.0f};
};

class Model {
public:
    Model(std::string name, std::shared_ptr<Mesh> mesh)
        : name_(std::move(name))
        , mesh_(std::move(mesh))
    {
        rebuildTransform();
    }

    void update(float deltaSeconds, bool animate)
    {
        if (!animate) {
            return;
        }

        rotation_ += angularVelocity_ * deltaSeconds;
        rebuildTransform();
    }

    void setPosition(Vec3 position)
    {
        position_ = position;
        rebuildTransform();
    }

    void setRotation(Vec3 rotation)
    {
        rotation_ = rotation;
        rebuildTransform();
    }

    void setScale(Vec3 scale)
    {
        scale_ = scale;
        rebuildTransform();
    }

    void setAngularVelocity(Vec3 velocity)
    {
        angularVelocity_ = velocity;
    }

    void setMaterial(Material material)
    {
        material_ = material;
    }

    void resetRotation()
    {
        rotation_ = {};
        rebuildTransform();
    }

    const std::string& name() const
    {
        return name_;
    }

    const Mesh& mesh() const
    {
        return *mesh_;
    }

    const Material& material() const
    {
        return material_;
    }

    const Mat4& transform() const
    {
        return transform_;
    }

    Vec3 worldCenter() const
    {
        return position_ + mesh_->bounds().center;
    }

    float worldRadius() const
    {
        const float maxScale = std::max(scale_.x, std::max(scale_.y, scale_.z));
        return mesh_->bounds().radius * maxScale;
    }

private:
    void rebuildTransform()
    {
        transform_ = Mat4::translation(position_) * Mat4::rotationY(rotation_.y) * Mat4::rotationX(rotation_.x) *
            Mat4::rotationZ(rotation_.z) * Mat4::scale(scale_);
    }

    std::string name_;
    std::shared_ptr<Mesh> mesh_;
    Material material_;
    Vec3 position_ = {};
    Vec3 rotation_ = {};
    Vec3 scale_ = {1.0f, 1.0f, 1.0f};
    Vec3 angularVelocity_ = {};
    Mat4 transform_ = Mat4::identity();
};

} // namespace renderer
