#include "Shader.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace renderer {

namespace {

GLuint compileShader(GLenum type, const char* source)
{
    const GLuint shader = glApi.createShader(type);
    glApi.shaderSource(shader, 1, &source, nullptr);
    glApi.compileShader(shader);

    GLint ok = GL_FALSE;
    glApi.getShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (ok == GL_TRUE) {
        return shader;
    }

    GLint logLength = 0;
    glApi.getShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
    std::string log(static_cast<size_t>(std::max(logLength, 1)), '\0');
    glApi.getShaderInfoLog(shader, logLength, nullptr, log.data());
    glApi.deleteShader(shader);
    throw std::runtime_error("Shader compilation failed:\n" + log);
}

} // namespace

Shader::Shader(const char* vertexSource, const char* fragmentSource)
{
    const GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    const GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    program_ = glApi.createProgram();

    glApi.attachShader(program_, vertexShader);
    glApi.attachShader(program_, fragmentShader);
    glApi.bindAttribLocation(program_, 0, "aPosition");
    glApi.bindAttribLocation(program_, 1, "aNormal");
    glApi.bindAttribLocation(program_, 2, "aColor");
    glApi.linkProgram(program_);

    glApi.deleteShader(vertexShader);
    glApi.deleteShader(fragmentShader);

    GLint ok = GL_FALSE;
    glApi.getProgramiv(program_, GL_LINK_STATUS, &ok);
    if (ok == GL_TRUE) {
        return;
    }

    GLint logLength = 0;
    glApi.getProgramiv(program_, GL_INFO_LOG_LENGTH, &logLength);
    std::string log(static_cast<size_t>(std::max(logLength, 1)), '\0');
    glApi.getProgramInfoLog(program_, logLength, nullptr, log.data());
    glApi.deleteProgram(program_);
    program_ = 0;
    throw std::runtime_error("Program link failed:\n" + log);
}

Shader::Shader(Shader&& other) noexcept
    : program_(std::exchange(other.program_, 0))
    , uniformCache_(std::move(other.uniformCache_))
{
}

Shader& Shader::operator=(Shader&& other) noexcept
{
    if (this != &other) {
        if (program_ != 0) {
            glApi.deleteProgram(program_);
        }
        program_ = std::exchange(other.program_, 0);
        uniformCache_ = std::move(other.uniformCache_);
    }
    return *this;
}

Shader::~Shader()
{
    if (program_ != 0) {
        glApi.deleteProgram(program_);
    }
}

void Shader::use() const
{
    glApi.useProgram(program_);
}

void Shader::setMat4(const char* name, const Mat4& value) const
{
    glApi.uniformMatrix4fv(uniformLocation(name), 1, GL_FALSE, value.value.data());
}

void Shader::setVec3(const char* name, Vec3 value) const
{
    glApi.uniform3f(uniformLocation(name), value.x, value.y, value.z);
}

void Shader::setFloat(const char* name, float value) const
{
    glApi.uniform1f(uniformLocation(name), value);
}

GLint Shader::uniformLocation(const char* name) const
{
    const auto found = uniformCache_.find(name);
    if (found != uniformCache_.end()) {
        return found->second;
    }

    const GLint location = glApi.getUniformLocation(program_, name);
    if (location < 0) {
        throw std::runtime_error(std::string("Failed to find shader uniform: ") + name);
    }
    uniformCache_.emplace(name, location);
    return location;
}

} // namespace renderer
