#pragma once

#include <windows.h>

#include <string>

namespace renderer {

class Window {
public:
    Window(const wchar_t* title, int width, int height);
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    ~Window();

    HDC dc() const;
    RECT clientRect() const;
    void setTitle(const std::wstring& title);

private:
    static LRESULT CALLBACK windowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

    HWND handle_ = nullptr;
    HDC dc_ = nullptr;
};

} // namespace renderer
