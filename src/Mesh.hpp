#pragma once

#include "Math.hpp"
#include "OpenGL.hpp"

#include <vector>

namespace renderer {

struct Vertex {
    Vec3 position = {};
    Vec3 normal = {0.0f, 1.0f, 0.0f};
    Vec3 color = {1.0f, 1.0f, 1.0f};
};

struct Bounds {
    Vec3 center = {};
    float radius = 1.0f;
};

class Mesh {
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices, bool requireVertexArray);
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;
    ~Mesh();

    static Mesh createCube(bool requireVertexArray);

    void draw() const;
    Bounds bounds() const;

private:
    GLuint vertexArray_ = 0;
    GLuint vertexBuffer_ = 0;
    GLuint indexBuffer_ = 0;
    GLsizei indexCount_ = 0;
    Bounds bounds_ = {};
};

} // namespace renderer
