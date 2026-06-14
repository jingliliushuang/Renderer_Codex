#include "OpenGL.hpp"

#include <stdexcept>

namespace renderer {

OpenGLApi glApi;

void* loadOpenGLFunction(const char* name)
{
    void* proc = reinterpret_cast<void*>(wglGetProcAddress(name));
    if (proc != nullptr && proc != reinterpret_cast<void*>(1) && proc != reinterpret_cast<void*>(2) &&
        proc != reinterpret_cast<void*>(3) && proc != reinterpret_cast<void*>(-1)) {
        return proc;
    }

    static HMODULE opengl32 = LoadLibraryA("opengl32.dll");
    return opengl32 != nullptr ? reinterpret_cast<void*>(GetProcAddress(opengl32, name)) : nullptr;
}

void OpenGLApi::load()
{
    createShader = requireOpenGLFunction<PFNGLCREATESHADERPROC>("glCreateShader");
    shaderSource = requireOpenGLFunction<PFNGLSHADERSOURCEPROC>("glShaderSource");
    compileShader = requireOpenGLFunction<PFNGLCOMPILESHADERPROC>("glCompileShader");
    getShaderiv = requireOpenGLFunction<PFNGLGETSHADERIVPROC>("glGetShaderiv");
    getShaderInfoLog = requireOpenGLFunction<PFNGLGETSHADERINFOLOGPROC>("glGetShaderInfoLog");
    deleteShader = requireOpenGLFunction<PFNGLDELETESHADERPROC>("glDeleteShader");
    createProgram = requireOpenGLFunction<PFNGLCREATEPROGRAMPROC>("glCreateProgram");
    attachShader = requireOpenGLFunction<PFNGLATTACHSHADERPROC>("glAttachShader");
    bindAttribLocation = requireOpenGLFunction<PFNGLBINDATTRIBLOCATIONPROC>("glBindAttribLocation");
    linkProgram = requireOpenGLFunction<PFNGLLINKPROGRAMPROC>("glLinkProgram");
    getProgramiv = requireOpenGLFunction<PFNGLGETPROGRAMIVPROC>("glGetProgramiv");
    getProgramInfoLog = requireOpenGLFunction<PFNGLGETPROGRAMINFOLOGPROC>("glGetProgramInfoLog");
    useProgram = requireOpenGLFunction<PFNGLUSEPROGRAMPROC>("glUseProgram");
    deleteProgram = requireOpenGLFunction<PFNGLDELETEPROGRAMPROC>("glDeleteProgram");
    genBuffers = requireOpenGLFunction<PFNGLGENBUFFERSPROC>("glGenBuffers");
    bindBuffer = requireOpenGLFunction<PFNGLBINDBUFFERPROC>("glBindBuffer");
    bufferData = requireOpenGLFunction<PFNGLBUFFERDATAPROC>("glBufferData");
    deleteBuffers = requireOpenGLFunction<PFNGLDELETEBUFFERSPROC>("glDeleteBuffers");
    enableVertexAttribArray = requireOpenGLFunction<PFNGLENABLEVERTEXATTRIBARRAYPROC>("glEnableVertexAttribArray");
    vertexAttribPointer = requireOpenGLFunction<PFNGLVERTEXATTRIBPOINTERPROC>("glVertexAttribPointer");
    getUniformLocation = requireOpenGLFunction<PFNGLGETUNIFORMLOCATIONPROC>("glGetUniformLocation");
    uniform1f = requireOpenGLFunction<PFNGLUNIFORM1FPROC>("glUniform1f");
    uniform3f = requireOpenGLFunction<PFNGLUNIFORM3FPROC>("glUniform3f");
    uniformMatrix4fv = requireOpenGLFunction<PFNGLUNIFORMMATRIX4FVPROC>("glUniformMatrix4fv");

    genVertexArrays = optionalOpenGLFunction<PFNGLGENVERTEXARRAYSPROC>("glGenVertexArrays");
    bindVertexArray = optionalOpenGLFunction<PFNGLBINDVERTEXARRAYPROC>("glBindVertexArray");
    deleteVertexArrays = optionalOpenGLFunction<PFNGLDELETEVERTEXARRAYSPROC>("glDeleteVertexArrays");
}

OpenGLContext::OpenGLContext(HDC dc)
    : dc_(dc)
{
    HGLRC temporaryContext = wglCreateContext(dc_);
    if (temporaryContext == nullptr || wglMakeCurrent(dc_, temporaryContext) == FALSE) {
        throw std::runtime_error("Failed to create a temporary OpenGL context.");
    }

    auto createContextAttribs =
        optionalOpenGLFunction<PFNWGLCREATECONTEXTATTRIBSARBPROC>("wglCreateContextAttribsARB");

    if (createContextAttribs != nullptr) {
        const int attribs[] = {
            WGL_CONTEXT_MAJOR_VERSION_ARB,
            3,
            WGL_CONTEXT_MINOR_VERSION_ARB,
            3,
            WGL_CONTEXT_PROFILE_MASK_ARB,
            WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
            0,
        };

        HGLRC modernContext = createContextAttribs(dc_, nullptr, attribs);
        if (modernContext != nullptr) {
            wglMakeCurrent(nullptr, nullptr);
            wglDeleteContext(temporaryContext);
            context_ = modernContext;
            isCoreProfile_ = true;

            if (wglMakeCurrent(dc_, context_) == FALSE) {
                throw std::runtime_error("Failed to activate the OpenGL 3.3 context.");
            }
        }
    }

    if (context_ == nullptr) {
        context_ = temporaryContext;
        isCoreProfile_ = false;
    }

    swapInterval_ = optionalOpenGLFunction<PFNWGLSWAPINTERVALEXTPROC>("wglSwapIntervalEXT");
    setVSync(true);
}

OpenGLContext::~OpenGLContext()
{
    wglMakeCurrent(nullptr, nullptr);
    if (context_ != nullptr) {
        wglDeleteContext(context_);
    }
}

bool OpenGLContext::isCoreProfile() const
{
    return isCoreProfile_;
}

void OpenGLContext::setVSync(bool enabled)
{
    if (swapInterval_ != nullptr) {
        swapInterval_(enabled ? 1 : 0);
    }
}

} // namespace renderer
