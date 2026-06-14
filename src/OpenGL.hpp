#pragma once

#include <windows.h>
#include <gl/GL.h>

#include <cstddef>
#include <stdexcept>
#include <string>

#ifndef APIENTRYP
#define APIENTRYP APIENTRY*
#endif

#ifndef GL_ARRAY_BUFFER
#define GL_ARRAY_BUFFER 0x8892
#endif

#ifndef GL_ELEMENT_ARRAY_BUFFER
#define GL_ELEMENT_ARRAY_BUFFER 0x8893
#endif

#ifndef GL_STATIC_DRAW
#define GL_STATIC_DRAW 0x88E4
#endif

#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER 0x8B31
#endif

#ifndef GL_FRAGMENT_SHADER
#define GL_FRAGMENT_SHADER 0x8B30
#endif

#ifndef GL_COMPILE_STATUS
#define GL_COMPILE_STATUS 0x8B81
#endif

#ifndef GL_LINK_STATUS
#define GL_LINK_STATUS 0x8B82
#endif

#ifndef GL_INFO_LOG_LENGTH
#define GL_INFO_LOG_LENGTH 0x8B84
#endif

#ifndef WGL_CONTEXT_MAJOR_VERSION_ARB
#define WGL_CONTEXT_MAJOR_VERSION_ARB 0x2091
#endif

#ifndef WGL_CONTEXT_MINOR_VERSION_ARB
#define WGL_CONTEXT_MINOR_VERSION_ARB 0x2092
#endif

#ifndef WGL_CONTEXT_PROFILE_MASK_ARB
#define WGL_CONTEXT_PROFILE_MASK_ARB 0x9126
#endif

#ifndef WGL_CONTEXT_CORE_PROFILE_BIT_ARB
#define WGL_CONTEXT_CORE_PROFILE_BIT_ARB 0x00000001
#endif

using GLsizeiptr = ptrdiff_t;
using GLchar = char;

using PFNGLCREATESHADERPROC = GLuint(APIENTRYP)(GLenum type);
using PFNGLSHADERSOURCEPROC = void(APIENTRYP)(GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
using PFNGLCOMPILESHADERPROC = void(APIENTRYP)(GLuint shader);
using PFNGLGETSHADERIVPROC = void(APIENTRYP)(GLuint shader, GLenum pname, GLint* params);
using PFNGLGETSHADERINFOLOGPROC = void(APIENTRYP)(GLuint shader, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
using PFNGLDELETESHADERPROC = void(APIENTRYP)(GLuint shader);
using PFNGLCREATEPROGRAMPROC = GLuint(APIENTRYP)();
using PFNGLATTACHSHADERPROC = void(APIENTRYP)(GLuint program, GLuint shader);
using PFNGLBINDATTRIBLOCATIONPROC = void(APIENTRYP)(GLuint program, GLuint index, const GLchar* name);
using PFNGLLINKPROGRAMPROC = void(APIENTRYP)(GLuint program);
using PFNGLGETPROGRAMIVPROC = void(APIENTRYP)(GLuint program, GLenum pname, GLint* params);
using PFNGLGETPROGRAMINFOLOGPROC = void(APIENTRYP)(GLuint program, GLsizei bufSize, GLsizei* length, GLchar* infoLog);
using PFNGLUSEPROGRAMPROC = void(APIENTRYP)(GLuint program);
using PFNGLDELETEPROGRAMPROC = void(APIENTRYP)(GLuint program);
using PFNGLGENBUFFERSPROC = void(APIENTRYP)(GLsizei n, GLuint* buffers);
using PFNGLBINDBUFFERPROC = void(APIENTRYP)(GLenum target, GLuint buffer);
using PFNGLBUFFERDATAPROC = void(APIENTRYP)(GLenum target, GLsizeiptr size, const void* data, GLenum usage);
using PFNGLDELETEBUFFERSPROC = void(APIENTRYP)(GLsizei n, const GLuint* buffers);
using PFNGLENABLEVERTEXATTRIBARRAYPROC = void(APIENTRYP)(GLuint index);
using PFNGLVERTEXATTRIBPOINTERPROC =
    void(APIENTRYP)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void* pointer);
using PFNGLGETUNIFORMLOCATIONPROC = GLint(APIENTRYP)(GLuint program, const GLchar* name);
using PFNGLUNIFORM1FPROC = void(APIENTRYP)(GLint location, GLfloat v0);
using PFNGLUNIFORM3FPROC = void(APIENTRYP)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
using PFNGLUNIFORMMATRIX4FVPROC = void(APIENTRYP)(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
using PFNGLGENVERTEXARRAYSPROC = void(APIENTRYP)(GLsizei n, GLuint* arrays);
using PFNGLBINDVERTEXARRAYPROC = void(APIENTRYP)(GLuint array);
using PFNGLDELETEVERTEXARRAYSPROC = void(APIENTRYP)(GLsizei n, const GLuint* arrays);
using PFNWGLCREATECONTEXTATTRIBSARBPROC = HGLRC(WINAPI*)(HDC hDC, HGLRC hShareContext, const int* attribList);
using PFNWGLSWAPINTERVALEXTPROC = BOOL(WINAPI*)(int interval);

namespace renderer {

void* loadOpenGLFunction(const char* name);

template <typename T>
T requireOpenGLFunction(const char* name)
{
    void* proc = loadOpenGLFunction(name);
    if (proc == nullptr) {
        throw std::runtime_error(std::string("Failed to load OpenGL function: ") + name);
    }
    return reinterpret_cast<T>(proc);
}

template <typename T>
T optionalOpenGLFunction(const char* name)
{
    return reinterpret_cast<T>(loadOpenGLFunction(name));
}

struct OpenGLApi {
    PFNGLCREATESHADERPROC createShader = nullptr;
    PFNGLSHADERSOURCEPROC shaderSource = nullptr;
    PFNGLCOMPILESHADERPROC compileShader = nullptr;
    PFNGLGETSHADERIVPROC getShaderiv = nullptr;
    PFNGLGETSHADERINFOLOGPROC getShaderInfoLog = nullptr;
    PFNGLDELETESHADERPROC deleteShader = nullptr;
    PFNGLCREATEPROGRAMPROC createProgram = nullptr;
    PFNGLATTACHSHADERPROC attachShader = nullptr;
    PFNGLBINDATTRIBLOCATIONPROC bindAttribLocation = nullptr;
    PFNGLLINKPROGRAMPROC linkProgram = nullptr;
    PFNGLGETPROGRAMIVPROC getProgramiv = nullptr;
    PFNGLGETPROGRAMINFOLOGPROC getProgramInfoLog = nullptr;
    PFNGLUSEPROGRAMPROC useProgram = nullptr;
    PFNGLDELETEPROGRAMPROC deleteProgram = nullptr;
    PFNGLGENBUFFERSPROC genBuffers = nullptr;
    PFNGLBINDBUFFERPROC bindBuffer = nullptr;
    PFNGLBUFFERDATAPROC bufferData = nullptr;
    PFNGLDELETEBUFFERSPROC deleteBuffers = nullptr;
    PFNGLENABLEVERTEXATTRIBARRAYPROC enableVertexAttribArray = nullptr;
    PFNGLVERTEXATTRIBPOINTERPROC vertexAttribPointer = nullptr;
    PFNGLGETUNIFORMLOCATIONPROC getUniformLocation = nullptr;
    PFNGLUNIFORM1FPROC uniform1f = nullptr;
    PFNGLUNIFORM3FPROC uniform3f = nullptr;
    PFNGLUNIFORMMATRIX4FVPROC uniformMatrix4fv = nullptr;
    PFNGLGENVERTEXARRAYSPROC genVertexArrays = nullptr;
    PFNGLBINDVERTEXARRAYPROC bindVertexArray = nullptr;
    PFNGLDELETEVERTEXARRAYSPROC deleteVertexArrays = nullptr;

    void load();
};

extern OpenGLApi glApi;

class OpenGLContext {
public:
    explicit OpenGLContext(HDC dc);
    OpenGLContext(const OpenGLContext&) = delete;
    OpenGLContext& operator=(const OpenGLContext&) = delete;
    ~OpenGLContext();

    bool isCoreProfile() const;
    void setVSync(bool enabled);

private:
    HDC dc_ = nullptr;
    HGLRC context_ = nullptr;
    PFNWGLSWAPINTERVALEXTPROC swapInterval_ = nullptr;
    bool isCoreProfile_ = false;
};

} // namespace renderer
