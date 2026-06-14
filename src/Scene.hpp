#pragma once

#include "Camera.hpp"
#include "Input.hpp"
#include "Model.hpp"
#include "Ray.hpp"

#include <optional>
#include <vector>

namespace renderer {

struct DirectionalLight {
    Vec3 direction = normalize({-0.35f, -1.0f, -0.55f});
    Vec3 color = {1.0f, 0.95f, 0.86f};
    float intensity = 1.2f;
};

struct AmbientLight {
    Vec3 color = {0.50f, 0.62f, 0.76f};
    float intensity = 0.22f;
};

class Scene {
public:
    static Scene createDefault(bool requireVertexArray);

    void reset();
    void update(const Input& input, float deltaSeconds);
    bool raycast(const Ray& ray, RayHit& hit) const;
    void refreshCameraHit();

    Camera& camera();
    const Camera& camera() const;
    const std::vector<Model>& models() const;
    const DirectionalLight& sun() const;
    const AmbientLight& ambient() const;
    const std::optional<RayHit>& cameraHit() const;

    bool wireframe() const;
    bool paused() const;
    bool vsync() const;
    void toggleWireframe();
    void togglePaused();
    void toggleVSync();

private:
    Camera camera_;
    std::vector<Model> models_;
    DirectionalLight sun_;
    AmbientLight ambient_;
    std::optional<RayHit> cameraHit_;
    bool wireframe_ = false;
    bool paused_ = false;
    bool vsync_ = true;
};

} // namespace renderer
