# Kurukshetra

> **A 2D turn-based RPG and custom OpenGL 3.3 game engine inspired by the Mahabharata.**  
> Built by **Team Pandavas** (Team ID: `145492`) for **Smart India Hackathon 2026** — Problem Statement `SIH26208` (*Student Innovation — Toys & Games / Software*).

## Overview

**Kurukshetra** is a 2D turn-based RPG combining tactical combat with 2D adventure elements, bringing the epic battle between **Bheem** and **Duryodhan** near **Dwaipayana Lake** to a new generation through an interactive experience.

Under the hood, it runs on a custom in-house **C++20 / OpenGL 3.3** 2D engine designed for modular state management, sprite-sheet animation, and real-time video/audio playback.

## Media & Design Links

- **Concept Video**: [Watch on Google Drive](https://drive.google.com/file/d/1CzvijTEKYQGY949oTIS4v7svZtB4XyX8/view)
- **Battle Workflow Flowchart**: [View on Figma](https://www.figma.com/board/HcI4pRGhII7WNCVHQyvofm/Flow-Chart-Template--Copy-?node-id=11303-850&t=mwWutGbba6qjLqWn-4)

## Innovation & Gameplay Highlights

- **Custom In-House 2D Engine**: Built from scratch with C++, OpenGL 3.3, GLFW, GLM, stb_image, Dear ImGui, and libVLC.
- **Modular State Machine**: `Initialize State` -> `Pre-loop Arrangement` -> `Update` -> `Render` -> `Input` for clean transitions across menus, battles, adventure scenes, and cinematics.
- **Expandable Architecture**: Designed to scale across characters, abilities, boss battles, chapters, and story-driven mini-games.

## Engine Features

- **Batched 2D Quad Renderer (`Renderer2D`)**: Dynamic vertex/index batching (up to 1,000 quads per batch with automatic mid-frame flush), 32 texture slots with path-based texture caching, rotated quad drawing, and wireframe debug rectangles (`draw_rect`).
- **Sprite Sheet & Animation (`Subtexture`, `Animation`)**: Tile-based UV slicing, delta-time playback, looping, and ping-pong animation modes.
- **Orthographic Camera (`Camera`)**: 2D projection and view-projection matrix updates with automatic framebuffer resize handling.
- **Video Playback (`VideoPlayer`)**: Hardware/software decoded video streaming into OpenGL textures via libVLC (`RV32` pixel buffer callbacks).
- **Window, Time & Input (`Window`, `Clock`, `Input`)**: GLFW window/context lifecycle, Dear ImGui overlay integration, high-resolution frame delta timing, and keyboard/mouse queries.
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
│   ├── input.h
│   ├── log.h
│   ├── renderer.h
│   ├── shader.h
│   ├── subtexture.h
│   ├── texture.h
│   ├── time.h
│   ├── vao.h
│   ├── vbo.h
│   ├── video.h
│   └── window.h
├── dependencies/         # Vendored headers and Windows x64 import libraries
│   ├── includes/         # GLAD, GLFW, GLM, ImGui, KHR, stb_image, libVLC
│   └── lib/              # glfw3.lib, libvlc.lib, libvlccore.lib
├── resources/            # Runtime shaders, textures, and media
│   ├── shaders/
│   ├── textures/
│   └── videos/
├── *.cpp                 # Engine implementation & demo entry point
├── CMakeLists.txt        # CMake build (kurukshetra_core + kurukshetra)
├── kurukshetra.sln       # Visual Studio solution
├── kurukshetra.vcxproj   # MSBuild project configuration
├── .clang-format
└── .editorconfig
```

## Dependencies

| Library | Role |
|---|---|
| **GLAD** | OpenGL 3.3 Core function loader |
| **GLFW 3** | Window creation, input, and OpenGL context |
| **GLM** | Vectors, matrices, and orthographic projection |
| **Dear ImGui** | Immediate-mode debug/stats overlay |
| **stb_image** | PNG/JPEG texture loading |
| **libVLC** | Video/audio decoding to `RV32` memory buffers |

> **Runtime note:** The MSBuild post-build step automatically copies `libvlc.dll`, `libvlccore.dll`, and `plugins/` from `C:\Program Files\VideoLAN\VLC` to the output folder when VLC is installed.

## Building (Windows x64 / MSVC)

Open `kurukshetra.sln` in Visual Studio 2022/2026 and build **Release | x64**, or run MSBuild from a Developer PowerShell:

```powershell
msbuild kurukshetra.sln /p:Configuration=Release /p:Platform=x64 /m
```

If using Visual Studio 2026 (`v145` toolset) without the `v143` build tools installed:

```powershell
msbuild kurukshetra.sln /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v145 /m
```

Alternatively, build with CMake:

```powershell
cmake -B build -A x64
cmake --build build --config Release
```

## Minimal Usage Example

```cpp
#include "headers/animation.h"
#include "headers/renderer.h"
#include "headers/time.h"

int main()
{
    Renderer2D renderer(1280, 720, "Kurukshetra Engine");
    renderer.set_shader("resources/shaders/default.shader");
    const int sprite_slot = renderer.set_texture("resources/textures/ideal_bheem.png");
    renderer.set_sampler_array("text");
    renderer.vsync(1);

    Animation idle(renderer.get_texture_address(sprite_slot), 1, 0.095f, { 372.0f, 530.0f }, true, true);
    for (int i = 0; i < 6; i++)
    {
        idle.push({ 0.0f, static_cast<float>(i) });
    }

    kurukshetra::Clock clock;
    while (!renderer.is_window_closed())
    {
        idle.update(clock.tick());
        renderer.set_colors(0.0f, 0.0f, 0.0f, 1.0f);
        renderer.Begin_Scene(0);
        renderer.draw_quad({ 100.0f, 60.0f }, { 300.0f, 300.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, idle.get_current_frame(), sprite_slot);
        renderer.End_Scene();
    }

    return 0;
}
```

## Running & Smoke Test

Run from the `kurukshetra/` directory so relative `resources/` paths resolve:

```powershell
.\x64\Release\kurukshetra.exe
```

For a single-frame smoke test:

```powershell
.\x64\Release\kurukshetra.exe --smoke-test
```

## Roadmap

- Expand turn-based battle state machine and adventure chapter progression.
- Add enemy AI, combat abilities, and story-driven mini-games.
- Add lightweight audio engine for sound effects and music independent of `VideoPlayer`.
- Performance profiling and multi-chapter asset streaming.

## References & Inspirations

- **Cultural & Narrative**: *Bhagavad Gita*, *Kurukshetra: The Great War of Mahabharata*, B.R. Chopra's *Mahabharat*
- **Game Design Inspirations**: *Undertale*, *Pokémon Sapphire*, *Clair Obscur: Expedition 33*, *Persona 3 Reload*, *Dragon Ball Z: Budokai 3*
- **Tools**: Visual Studio, Aseprite, Adobe Illustrator, docsGL

## License

Licensed under the [MIT License](LICENSE).
