#include "Scene.hpp"

#include <limits>

namespace renderer {

namespace {

bool intersectSphere(const Ray& ray, Vec3 center, float radius, float& distance)
{
    const Vec3 oc = ray.origin - center;
    const float a = dot(ray.direction, ray.direction);
    const float b = 2.0f * dot(oc, ray.direction);
    const float c = dot(oc, oc) - radius * radius;
    const float discriminant = b * b - 4.0f * a * c;
    if (discriminant < 0.0f) {
        return false;
    }

    const float sqrtDiscriminant = std::sqrt(discriminant);
    const float nearDistance = (-b - sqrtDiscriminant) / (2.0f * a);
    const float farDistance = (-b + sqrtDiscriminant) / (2.0f * a);
    distance = nearDistance > 0.0f ? nearDistance : farDistance;
    return distance > 0.0f;
}

} // namespace

Scene Scene::createDefault(bool requireVertexArray)
{
    Scene scene;
    scene.camera_.reset();

    auto cubeMesh = std::make_shared<Mesh>(Mesh::createCube(requireVertexArray));

    Model mainCube("Main Cube", cubeMesh);
    mainCube.setAngularVelocity({0.43f, 1.0f, 0.0f});
    mainCube.setMaterial({{1.0f, 1.0f, 1.0f}});
    scene.models_.push_back(std::move(mainCube));

    Model smallCube("Small Cube", cubeMesh);
    smallCube.setPosition({2.4f, -0.15f, -2.0f});
    smallCube.setScale({0.45f, 0.45f, 0.45f});
    smallCube.setAngularVelocity({-0.25f, 0.75f, 0.2f});
    smallCube.setMaterial({{0.65f, 0.90f, 1.0f}});
    scene.models_.push_back(std::move(smallCube));

    return scene;
}

void Scene::reset()
{
    camera_.reset();
    paused_ = false;
    wireframe_ = false;
    for (Model& model : models_) {
        model.resetRotation();
    }
    refreshCameraHit();
}

void Scene::update(const Input& input, float deltaSeconds)
{
    camera_.update(input, deltaSeconds);
    for (Model& model : models_) {
        model.update(deltaSeconds, !paused_);
    }
    refreshCameraHit();
}

bool Scene::raycast(const Ray& ray, RayHit& hit) const
{
    bool found = false;
    float closest = std::numeric_limits<float>::max();

    for (const Model& model : models_) {
        float distance = 0.0f;
        if (!intersectSphere(ray, model.worldCenter(), model.worldRadius(), distance) || distance >= closest) {
            continue;
        }

        closest = distance;
        found = true;
        hit.modelName = model.name();
        hit.distance = distance;
        hit.point = ray.at(distance);
        hit.normal = normalize(hit.point - model.worldCenter());
    }

    return found;
}

void Scene::refreshCameraHit()
{
    RayHit hit;
    cameraHit_ = raycast(camera_.forwardRay(), hit) ? std::optional<RayHit>(hit) : std::nullopt;
}

Camera& Scene::camera()
{
    return camera_;
}

const Camera& Scene::camera() const
{
    return camera_;
}

const std::vector<Model>& Scene::models() const
{
    return models_;
}

const DirectionalLight& Scene::sun() const
{
    return sun_;
}

const AmbientLight& Scene::ambient() const
{
    return ambient_;
}

const std::optional<RayHit>& Scene::cameraHit() const
{
    return cameraHit_;
}

bool Scene::wireframe() const
{
    return wireframe_;
}

bool Scene::paused() const
{
    return paused_;
}

bool Scene::vsync() const
{
    return vsync_;
}

void Scene::toggleWireframe()
{
    wireframe_ = !wireframe_;
}

void Scene::togglePaused()
{
    paused_ = !paused_;
}

void Scene::toggleVSync()
{
    vsync_ = !vsync_;
}

} // namespace renderer
