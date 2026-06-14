# Basic OpenGL Renderer

A small C++17 renderer for Windows using Win32, WGL, and OpenGL. It creates a window, initializes an OpenGL context, loads modern OpenGL functions, builds a shader program, uploads indexed cube geometry, and draws a small scene with camera, lighting, model transforms, and ray picking data.

## Build

```powershell
cd G:\Codex
cmake -S . -B build
cmake --build build --config Release
```

## Run

```powershell
G:\Codex\build\Release\Renderer.exe
```

## What is included

- Win32 window creation.
- WGL OpenGL context creation with a 3.3 core profile when available.
- Runtime OpenGL function loading through `wglGetProcAddress`.
- `Shader` wrapper with cached uniform locations.
- `Mesh` abstraction for VAO/VBO/EBO ownership.
- `Model` abstraction for mesh instances, material tint, transform, and animation.
- `Scene` abstraction for camera, models, ambient light, directional light, toggles, and ray hit state.
- `Ray` and `RayHit` structures for camera-center picking.
- A lit scene with two cube model instances.
- Depth testing.
- Perspective and view matrix transforms.
- Keyboard camera controls.
- Wireframe, pause, reset, and VSync toggles.
- FPS and renderer state in the window title.
- A simple render loop with resize-aware viewport updates.

## Source layout

```text
src/main.cpp      Application loop and global hotkeys
src/Window.*      Win32 window and device context
src/OpenGL.*      WGL context and OpenGL function loading
src/Shader.*      Shader program lifecycle and uniforms
src/Mesh.*        GPU mesh buffers and built-in cube mesh
src/Model.hpp     Mesh instance, transform, material, animation
src/Scene.*       Models, lights, camera, state, ray picking
src/Camera.*      Free-fly camera and forward ray
src/Ray.hpp       Ray and hit result types
src/Math.hpp      Minimal Vec3 and Mat4 helpers
src/Input.*       Keyboard state helper
```

## Controls

```text
W / A / S / D  Move camera
Q / E          Move camera down / up
Arrow keys     Look around
Shift          Move faster
F              Toggle wireframe
Space          Pause / resume cube rotation
V              Toggle VSync
R              Reset camera and cube
Esc            Quit
```

## Next optimization directions

- Replace the hand-written OpenGL loader with GLAD or glad2 if you want broader extension coverage.
- Split shader source into external files and add hot reload for faster iteration.
- Add `Texture`, `Material`, and `RenderPass` abstractions before adding PBR or post-processing.
- Add CPU-side bounding boxes and frustum culling once scenes contain many models.
- Add an asset importer such as Assimp for OBJ/FBX/glTF model loading.
- Move per-frame light/camera data into uniform buffers when there are multiple shaders.
- Add a debug draw layer for rays, bounding volumes, normals, and light directions.
- Add error labels and debug output through `GL_KHR_debug` in debug builds.
