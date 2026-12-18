# Kurukshetra Engine

A lightweight Windows x64 OpenGL 2D rendering and media engine written in C++20.

## Features

- **Batched 2D Quad Renderer (`Renderer2D`)**: Dynamic vertex/index batching (up to 1,000 quads / 32 texture slots per draw call) with custom GLSL shader support.
- **Sprite Sheet & Animation (`Subtexture`, `Animation`)**: Tile-based UV slicing, frame-rate-independent playback, looping, and ping-pong animation modes.
- **Orthographic Camera (`Camera`)**: 2D projection and view-projection matrix updates.
- **Video Playback (`VideoPlayer`)**: Hardware/software decoded video streaming into OpenGL textures via libVLC (`RV32` pixel buffer callbacks).
- **Window & UI Integration (`Window`)**: GLFW window/context lifecycle with Dear ImGui (`glfw` + `opengl3`) overlay support.
- **Diagnostics (`log.h`, `error.h`)**: Header-only leveled logging (`LOG_INFO`, `LOG_WARN`, `LOG_ERROR`) and `GLcall(...)` OpenGL error checking.

## Repository Layout

```text
kurukshetra/
├── headers/              # Self-contained public engine headers
│   ├── animation.h
│   ├── application.h
│   ├── camera.h
│   ├── common.h
│   ├── error.h
│   ├── ibo.h
│   ├── log.h
│   ├── renderer.h
│   ├── shader.h
│   ├── subtexture.h
│   ├── texture.h
│   ├── vao.h
│   ├── vbo.h
│   ├── video.h
│   └── window.h
├── dependencies/         # Vendored headers and import libraries
│   ├── includes/         # GLAD, GLFW, GLM, ImGui, KHR, stb_image, libVLC
│   └── lib/              # glfw3.lib, libvlc.lib, libvlccore.lib
├── resources/            # Runtime shaders, textures, and sample media
│   ├── shaders/
│   ├── textures/
│   └── videos/
├── *.cpp                 # Engine implementation & demo entry point
├── kurukshetra.sln       # Visual Studio solution
├── kurukshetra.vcxproj   # MSBuild project configuration
├── .clang-format
└── .editorconfig
```

## Dependencies

All headers and Windows x64 import libraries are vendored under `dependencies/`:

| Library | Role |
|---|---|
| **GLAD** | OpenGL 3.3 Core function loader |
| **GLFW 3** | Window creation, input, and OpenGL context |
| **GLM** | Vectors, matrices, and orthographic projection |
| **Dear ImGui** | Immediate-mode debug/stats overlay |
| **stb_image** | PNG/JPEG texture loading |
| **libVLC** | Video decoding to `RV32` memory buffers |

> **Runtime note:** Ensure `libvlc.dll`, `libvlccore.dll`, and the VLC `plugins/` directory are available on `PATH` or alongside the executable when running with video playback.

## Building (Windows x64 / MSVC)

Open `kurukshetra.sln` in Visual Studio 2022/2026 and build **Release | x64**, or run MSBuild from a Developer PowerShell:

```powershell
msbuild kurukshetra.sln /p:Configuration=Release /p:Platform=x64 /m
```

If using Visual Studio 2026 (`v145` toolset) without the `v143` build tools installed:

```powershell
msbuild kurukshetra.sln /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v145 /m
```

## Minimal Usage Example

```cpp
#include "headers/animation.h"
#include "headers/renderer.h"

int main()
{
    Renderer2D renderer(1280, 720, "Kurukshetra Engine");
    renderer.set_shader("resources/shaders/default.shader");
    renderer.set_texture("resources/textures/ideal_bheem.png");
    renderer.set_sampler_array("text");
    renderer.vsync(1);

    Animation idle(renderer.get_texture_address(1), 1, 0.095f, { 372.0f, 530.0f }, true, true);
    for (int i = 0; i < 6; i++)
    {
        idle.push({ 0.0f, static_cast<float>(i) });
    }

    while (!renderer.is_window_closed())
    {
        idle.update(ImGui::GetIO().DeltaTime);
        renderer.set_colors(0.0f, 0.0f, 0.0f, 1.0f);
        renderer.Begin_Scene(0);
        renderer.draw_quad({ 100.0f, 60.0f }, { 300.0f, 300.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, idle.get_current_frame(), 1);
        renderer.End_Scene();
    }

    return 0;
}
```

## Smoke Test

Run the built binary from the `kurukshetra/` directory with `--smoke-test` to initialize the window, load shaders and textures, render one frame, and exit cleanly:

```powershell
.\x64\Release\kurukshetra.exe --smoke-test
```

## Roadmap

- Separate engine library target (`kurukshetra_core.lib`) from the sample/sandbox executable.
- Add CMake preset alongside `kurukshetra.sln` for cross-generator builds.
- Expand texture slot management beyond 32 static slots with automatic batch flushing.

## License

Licensed under the [MIT License](LICENSE).
