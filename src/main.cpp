#include "Input.hpp"
#include "OpenGL.hpp"
#include "Renderer.hpp"
#include "Scene.hpp"
#include "Window.hpp"

#include <algorithm>
#include <chrono>
#include <exception>
#include <string>
#include <windows.h>

using namespace renderer;

namespace {

void handleGlobalInput(const Input& input, OpenGLContext& context, Scene& scene)
{
    if (input.pressed(VK_ESCAPE)) {
        PostQuitMessage(0);
    }

    if (input.pressed(VK_SPACE)) {
        scene.togglePaused();
    }

    if (input.pressed('F')) {
        scene.toggleWireframe();
    }

    if (input.pressed('V')) {
        scene.toggleVSync();
        context.setVSync(scene.vsync());
    }

    if (input.pressed('R')) {
        scene.reset();
        context.setVSync(scene.vsync());
    }
}

std::wstring makeTitle(float fps, const Scene& scene, bool coreProfile)
{
    std::wstring title = L"OpenGL Renderer | ";
    title += std::to_wstring(static_cast<int>(fps + 0.5f));
    title += L" FPS | ";
    title += coreProfile ? L"Core 3.3" : L"Compatibility";
    title += scene.vsync() ? L" | VSync" : L" | No VSync";
    if (scene.wireframe()) {
        title += L" | Wireframe";
    }
    if (scene.paused()) {
        title += L" | Paused";
    }
    if (scene.cameraHit()) {
        title += L" | Hit: ";
        title += std::wstring(scene.cameraHit()->modelName.begin(), scene.cameraHit()->modelName.end());
    }
    return title;
}

int run()
{
    Window window(L"OpenGL Renderer", 1280, 720);
    OpenGLContext context(window.dc());
    glApi.load();

    Scene scene = Scene::createDefault(context.isCoreProfile());
    Renderer renderer(context.isCoreProfile());
    Input input;

    auto previousFrame = std::chrono::steady_clock::now();
    float fpsAccumulator = 0.0f;
    int fpsFrames = 0;

    MSG message = {};
    while (true) {
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE) != FALSE) {
            if (message.message == WM_QUIT) {
                return 0;
            }

            TranslateMessage(&message);
            DispatchMessageW(&message);
        }

        const auto now = std::chrono::steady_clock::now();
        float deltaSeconds = std::chrono::duration<float>(now - previousFrame).count();
        previousFrame = now;
        deltaSeconds = std::min(deltaSeconds, 0.1f);

        input.beginFrame();
        handleGlobalInput(input, context, scene);
        scene.update(input, deltaSeconds);

        const RECT rect = window.clientRect();
        const int width = std::max(1, static_cast<int>(rect.right - rect.left));
        const int height = std::max(1, static_cast<int>(rect.bottom - rect.top));

        renderer.draw(width, height, scene);
        SwapBuffers(window.dc());

        fpsAccumulator += deltaSeconds;
        ++fpsFrames;
        if (fpsAccumulator >= 0.5f) {
            window.setTitle(makeTitle(static_cast<float>(fpsFrames) / fpsAccumulator, scene, context.isCoreProfile()));
            fpsAccumulator = 0.0f;
            fpsFrames = 0;
        }

        input.endFrame();
    }
}

} // namespace

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int)
{
    try {
        return run();
    } catch (const std::exception& error) {
        MessageBoxA(nullptr, error.what(), "Renderer error", MB_OK | MB_ICONERROR);
        return 1;
    }
}
