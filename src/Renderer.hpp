#pragma once

#include "Scene.hpp"
#include "Shader.hpp"

namespace renderer {

class Renderer {
public:
    explicit Renderer(bool coreProfile);

    void draw(int width, int height, const Scene& scene);

private:
    Shader shader_;
};

} // namespace renderer
