#include "Mesh.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace renderer {

namespace {

Bounds calculateBounds(const std::vector<Vertex>& vertices)
{
    Bounds bounds;
    if (vertices.empty()) {
        return bounds;
    }

    Vec3 minPoint = vertices.front().position;
    Vec3 maxPoint = vertices.front().position;
    for (const Vertex& vertex : vertices) {
        minPoint.x = std::min(minPoint.x, vertex.position.x);
        minPoint.y = std::min(minPoint.y, vertex.position.y);
        minPoint.z = std::min(minPoint.z, vertex.position.z);
        maxPoint.x = std::max(maxPoint.x, vertex.position.x);
        maxPoint.y = std::max(maxPoint.y, vertex.position.y);
        maxPoint.z = std::max(maxPoint.z, vertex.position.z);
    }

    bounds.center = (minPoint + maxPoint) * 0.5f;
    for (const Vertex& vertex : vertices) {
        bounds.radius = std::max(bounds.radius, length(vertex.position - bounds.center));
    }
    return bounds;
}

} // namespace

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices, bool requireVertexArray)
    : indexCount_(static_cast<GLsizei>(indices.size()))
    , bounds_(calculateBounds(vertices))
{
    if (glApi.genVertexArrays != nullptr && glApi.bindVertexArray != nullptr) {
        glApi.genVertexArrays(1, &vertexArray_);
        glApi.bindVertexArray(vertexArray_);
    } else if (requireVertexArray) {
        throw std::runtime_error("OpenGL core profile requires vertex array objects, but glGenVertexArrays was not found.");
    }

    glApi.genBuffers(1, &vertexBuffer_);
    glApi.bindBuffer(GL_ARRAY_BUFFER, vertexBuffer_);
    glApi.bufferData(
        GL_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
        vertices.data(),
        GL_STATIC_DRAW);

    glApi.genBuffers(1, &indexBuffer_);
    glApi.bindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer_);
    glApi.bufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        static_cast<GLsizeiptr>(indices.size() * sizeof(GLuint)),
        indices.data(),
        GL_STATIC_DRAW);

    glApi.enableVertexAttribArray(0);
    glApi.vertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<const void*>(offsetof(Vertex, position)));

    glApi.enableVertexAttribArray(1);
    glApi.vertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<const void*>(offsetof(Vertex, normal)));

    glApi.enableVertexAttribArray(2);
    glApi.vertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<const void*>(offsetof(Vertex, color)));
}

Mesh::Mesh(Mesh&& other) noexcept
    : vertexArray_(std::exchange(other.vertexArray_, 0))
    , vertexBuffer_(std::exchange(other.vertexBuffer_, 0))
    , indexBuffer_(std::exchange(other.indexBuffer_, 0))
    , indexCount_(std::exchange(other.indexCount_, 0))
    , bounds_(other.bounds_)
{
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
    if (this != &other) {
        if (indexBuffer_ != 0) {
            glApi.deleteBuffers(1, &indexBuffer_);
        }
        if (vertexBuffer_ != 0) {
            glApi.deleteBuffers(1, &vertexBuffer_);
        }
        if (vertexArray_ != 0 && glApi.deleteVertexArrays != nullptr) {
            glApi.deleteVertexArrays(1, &vertexArray_);
        }

        vertexArray_ = std::exchange(other.vertexArray_, 0);
        vertexBuffer_ = std::exchange(other.vertexBuffer_, 0);
        indexBuffer_ = std::exchange(other.indexBuffer_, 0);
        indexCount_ = std::exchange(other.indexCount_, 0);
        bounds_ = other.bounds_;
    }
    return *this;
}

Mesh::~Mesh()
{
    if (indexBuffer_ != 0) {
        glApi.deleteBuffers(1, &indexBuffer_);
    }

    if (vertexBuffer_ != 0) {
        glApi.deleteBuffers(1, &vertexBuffer_);
    }

    if (vertexArray_ != 0 && glApi.deleteVertexArrays != nullptr) {
        glApi.deleteVertexArrays(1, &vertexArray_);
    }
}

Mesh Mesh::createCube(bool requireVertexArray)
{
    const std::vector<Vertex> vertices = {
        {{-1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {0.95f, 0.20f, 0.18f}},
        {{1.0f, -1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {0.98f, 0.70f, 0.22f}},
        {{1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {0.20f, 0.82f, 0.35f}},
        {{-1.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}, {0.16f, 0.55f, 0.98f}},

        {{1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, -1.0f}, {0.70f, 0.25f, 0.95f}},
        {{-1.0f, -1.0f, -1.0f}, {0.0f, 0.0f, -1.0f}, {0.12f, 0.86f, 0.86f}},
        {{-1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, -1.0f}, {0.95f, 0.95f, 0.25f}},
        {{1.0f, 1.0f, -1.0f}, {0.0f, 0.0f, -1.0f}, {0.90f, 0.35f, 0.55f}},

        {{-1.0f, -1.0f, -1.0f}, {-1.0f, 0.0f, 0.0f}, {0.95f, 0.20f, 0.18f}},
        {{-1.0f, -1.0f, 1.0f}, {-1.0f, 0.0f, 0.0f}, {0.98f, 0.70f, 0.22f}},
        {{-1.0f, 1.0f, 1.0f}, {-1.0f, 0.0f, 0.0f}, {0.20f, 0.82f, 0.35f}},
        {{-1.0f, 1.0f, -1.0f}, {-1.0f, 0.0f, 0.0f}, {0.16f, 0.55f, 0.98f}},

        {{1.0f, -1.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.70f, 0.25f, 0.95f}},
        {{1.0f, -1.0f, -1.0f}, {1.0f, 0.0f, 0.0f}, {0.12f, 0.86f, 0.86f}},
        {{1.0f, 1.0f, -1.0f}, {1.0f, 0.0f, 0.0f}, {0.95f, 0.95f, 0.25f}},
        {{1.0f, 1.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {0.90f, 0.35f, 0.55f}},

        {{-1.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {0.95f, 0.20f, 0.18f}},
        {{1.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {0.98f, 0.70f, 0.22f}},
        {{1.0f, 1.0f, -1.0f}, {0.0f, 1.0f, 0.0f}, {0.20f, 0.82f, 0.35f}},
        {{-1.0f, 1.0f, -1.0f}, {0.0f, 1.0f, 0.0f}, {0.16f, 0.55f, 0.98f}},

        {{-1.0f, -1.0f, -1.0f}, {0.0f, -1.0f, 0.0f}, {0.70f, 0.25f, 0.95f}},
        {{1.0f, -1.0f, -1.0f}, {0.0f, -1.0f, 0.0f}, {0.12f, 0.86f, 0.86f}},
        {{1.0f, -1.0f, 1.0f}, {0.0f, -1.0f, 0.0f}, {0.95f, 0.95f, 0.25f}},
        {{-1.0f, -1.0f, 1.0f}, {0.0f, -1.0f, 0.0f}, {0.90f, 0.35f, 0.55f}},
    };

    const std::vector<GLuint> indices = {
        0, 1, 2, 2, 3, 0,
        4, 5, 6, 6, 7, 4,
        8, 9, 10, 10, 11, 8,
        12, 13, 14, 14, 15, 12,
        16, 17, 18, 18, 19, 16,
        20, 21, 22, 22, 23, 20,
    };

    return Mesh(vertices, indices, requireVertexArray);
}

void Mesh::draw() const
{
    if (vertexArray_ != 0 && glApi.bindVertexArray != nullptr) {
        glApi.bindVertexArray(vertexArray_);
    } else {
        glApi.bindBuffer(GL_ARRAY_BUFFER, vertexBuffer_);
        glApi.bindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer_);
    }

    glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr);
}

Bounds Mesh::bounds() const
{
    return bounds_;
}

} // namespace renderer
