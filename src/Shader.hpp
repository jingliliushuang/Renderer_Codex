#pragma once

#include "Math.hpp"
#include "OpenGL.hpp"

#include <string>
#include <unordered_map>

namespace renderer {

class Shader {
public:
    Shader(const char* vertexSource, const char* fragmentSource);
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;
    ~Shader();

    void use() const;
    void setMat4(const char* name, const Mat4& value) const;
    void setVec3(const char* name, Vec3 value) const;
    void setFloat(const char* name, float value) const;

private:
    GLint uniformLocation(const char* name) const;

    GLuint program_ = 0;
    mutable std::unordered_map<std::string, GLint> uniformCache_;
};

} // namespace renderer
