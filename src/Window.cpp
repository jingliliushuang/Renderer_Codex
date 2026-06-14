#include "Window.hpp"

#include <stdexcept>

namespace renderer {

Window::Window(const wchar_t* title, int width, int height)
{
    WNDCLASSW windowClass = {};
    windowClass.style = CS_OWNDC;
    windowClass.lpfnWndProc = Window::windowProc;
    windowClass.hInstance = GetModuleHandleW(nullptr);
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.lpszClassName = L"BasicOpenGLRendererWindow";

    if (RegisterClassW(&windowClass) == 0) {
        throw std::runtime_error("Failed to register Win32 window class.");
    }

    RECT rect = {0, 0, width, height};
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

    handle_ = CreateWindowExW(
        0,
        windowClass.lpszClassName,
        title,
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        rect.right - rect.left,
        rect.bottom - rect.top,
        nullptr,
        nullptr,
        windowClass.hInstance,
        nullptr);

    if (handle_ == nullptr) {
        throw std::runtime_error("Failed to create Win32 window.");
    }

    dc_ = GetDC(handle_);
    if (dc_ == nullptr) {
        throw std::runtime_error("Failed to get Win32 device context.");
    }

    PIXELFORMATDESCRIPTOR pfd = {};
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    pfd.cStencilBits = 8;
    pfd.iLayerType = PFD_MAIN_PLANE;

    const int pixelFormat = ChoosePixelFormat(dc_, &pfd);
    if (pixelFormat == 0 || SetPixelFormat(dc_, pixelFormat, &pfd) == FALSE) {
        throw std::runtime_error("Failed to set an OpenGL pixel format.");
    }
}

Window::~Window()
{
    if (dc_ != nullptr && handle_ != nullptr) {
        ReleaseDC(handle_, dc_);
    }

    if (handle_ != nullptr) {
        DestroyWindow(handle_);
    }
}

HDC Window::dc() const
{
    return dc_;
}

RECT Window::clientRect() const
{
    RECT rect = {};
    GetClientRect(handle_, &rect);
    return rect;
}

void Window::setTitle(const std::wstring& title)
{
    SetWindowTextW(handle_, title.c_str());
}

LRESULT CALLBACK Window::windowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_CLOSE || message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}

} // namespace renderer
