<div align="center">

# ⚔️ Kurukshetra

**A 2D turn-based RPG and custom OpenGL 3.3 game engine inspired by the Mahabharata.**  
Built by **Team Pandavas**.

[![Language](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Graphics](https://img.shields.io/badge/OpenGL-3.3%20Core-5586A4?style=for-the-badge&logo=opengl&logoColor=white)](https://www.opengl.org/)
[![Platform](https://img.shields.io/badge/Platform-Windows%20x64-0078D6?style=for-the-badge&logo=windows&logoColor=white)](https://visualstudio.microsoft.com/)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](LICENSE)

[📐 Design Theory (PDF)](https://drive.google.com/file/d/1CzvijTEKYQGY949oTIS4v7svZtB4XyX8/view) · [🗺️ Battle Workflow (Figma)](https://www.figma.com/board/HcI4pRGhII7WNCVHQyvofm/Flow-Chart-Template--Copy-?node-id=11303-850&t=mwWutGbba6qjLqWn-4) · [🤝 Contributing](CONTRIBUTING.md) · [📋 Release Notes](RELEASE-NOTES.md)

</div>

---

## 📖 Overview

**Kurukshetra** is a 2D turn-based RPG that blends tactical combat with 2D adventure elements, bringing the legendary duel between **Bheem** and **Duryodhan** near **Dwaipayana Lake** to life through an interactive experience.

Under the hood, the game runs on a custom in-house **C++20 / OpenGL 3.3** 2D engine designed around modular state management, sprite-sheet animation, and hardware-accelerated video/audio playback.

---

## ✨ Highlights & Engine Features

| Area | Capabilities |
| :--- | :--- |
| 🎨 **Batched 2D Renderer (`Renderer2D`)** | Dynamic vertex/index batching (up to 1,000 quads per batch with automatic mid-frame flush), 32 texture slots with path-based caching, rotated quads, and wireframe debug rectangles (`draw_rect`). |
| 🎞️ **Sprite Animation (`Animation`, `Subtexture`)** | Tile-based UV slicing, delta-time playback, looping, and ping-pong animation modes. |
| 🎥 **Video & Audio (`VideoPlayer`)** | Real-time video decoding into OpenGL textures via libVLC (`RV32` pixel buffer callbacks) with graceful fallback. |
| 📷 **2D Camera (`Camera`)** | Orthographic projection and view-projection matrix updates with automatic framebuffer resize handling. |
| 🕹️ **Window, Time & Input (`Window`, `Clock`, `Input`)** | GLFW window/context lifecycle, Dear ImGui overlay integration, high-resolution frame delta timing, and keyboard/mouse queries. |
| 🩺 **Diagnostics (`log.h`, `error.h`)** | Header-only leveled logging (`LOG_INFO`, `LOG_WARN`, `LOG_ERROR`) and `GLcall(...)` OpenGL error checking. |

---

## 🔄 State Machine Architecture

```mermaid
flowchart LR
    A([START]) --> B[Initialize State]
    B --> C[Pre-loop Arrangement]
    C --> D[Update]
    D --> E[Render]
    E --> F[Input]
    F --> D
    F --> G([End])
```

- **Initialize State**: Sets up the active game state, shaders, textures, and media resources.
- **Pre-loop Arrangement**: Configures camera projection, sampler bindings, and initial entities.
- **Update & Input**: Processes game logic, player interactions, animations, and state transitions.
- **Render**: Batches and draws the current scene using OpenGL 3.3.

---

## 📁 Repository Layout

```text
kurukshetra/
├── headers/              # Self-contained public engine headers
│   ├── animation.h       # Sprite-sheet animation controller
│   ├── application.h     # Application config & entry point
│   ├── camera.h          # 2D orthographic camera
│   ├── common.h          # Shared Vertex layout
│   ├── error.h           # GLcall(...) error checking macro
│   ├── ibo.h             # Index Buffer Object wrapper
│   ├── input.h           # Keyboard & mouse input queries
│   ├── log.h             # Header-only leveled logger
│   ├── renderer.h        # Batched 2D quad & debug renderer
│   ├── shader.h          # GLSL shader loader & uniform helpers
│   ├── subtexture.h      # Sprite-sheet UV coordinate slicer
│   ├── texture.h         # OpenGL 2D texture wrapper
│   ├── time.h            # High-resolution frame Clock
│   ├── vao.h             # Vertex Array Object wrapper
│   ├── vbo.h             # Vertex Buffer Object wrapper
│   ├── video.h           # libVLC video playback wrapper
│   └── window.h          # GLFW + Dear ImGui window lifecycle
├── dependencies/         # Vendored headers & Windows x64 libraries
│   ├── includes/         # GLAD, GLFW, GLM, ImGui, KHR, stb_image, libVLC
│   └── lib/              # glfw3.lib, libvlc.lib, libvlccore.lib
├── resources/            # Runtime shaders, textures, and media
│   ├── shaders/
│   ├── textures/
│   └── videos/
├── *.cpp                 # Engine implementation & demo entry point
├── CMakeLists.txt        # CMake build (kurukshetra_core + kurukshetra)
├── kurukshetra.sln       # Visual Studio solution
└── kurukshetra.vcxproj   # MSBuild project configuration
```

---

## 🧩 Dependencies

All headers and Windows x64 import libraries are vendored under `dependencies/`:

| Library | Role |
| :--- | :--- |
| **GLAD** | OpenGL 3.3 Core function loader |
| **GLFW 3** | Window creation, input, and OpenGL context |
| **GLM** | Vectors, matrices, and orthographic projection |
| **Dear ImGui** | Immediate-mode debug/stats overlay |
| **stb_image** | PNG/JPEG texture loading |
| **libVLC** | Video/audio decoding to `RV32` memory buffers |

> 💡 **Runtime note:** The MSBuild post-build step automatically copies `libvlc.dll`, `libvlccore.dll`, and `plugins/` from `C:\Program Files\VideoLAN\VLC` to the output directory when VLC is installed.

---

## 🛠️ Building (Windows x64 / MSVC)

### Option 1: Visual Studio / MSBuild

Open `kurukshetra.sln` in Visual Studio 2022/2026 and build **Release | x64**, or run from a Developer PowerShell:

```powershell
msbuild kurukshetra.sln /p:Configuration=Release /p:Platform=x64 /m
```

If using Visual Studio 2026 (`v145` toolset) without `v143` build tools installed:

```powershell
msbuild kurukshetra.sln /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v145 /m
```

### Option 2: CMake

```powershell
cmake -B build -A x64
cmake --build build --config Release
```

---

## 🚀 Running & Smoke Test

Run from the `kurukshetra/` directory so relative `resources/` paths resolve:

```powershell
.\x64\Release\kurukshetra.exe
```

For a single-frame smoke test:

```powershell
.\x64\Release\kurukshetra.exe --smoke-test
```

---

## 💻 Minimal Usage Example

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

---

## 🗺️ Roadmap

- [ ] Expand turn-based battle state machine and adventure chapter progression
- [ ] Add enemy AI, combat abilities, and story-driven mini-games
- [ ] Add lightweight audio engine for SFX & music independent of `VideoPlayer`
- [ ] Performance profiling and multi-chapter asset streaming

---

## 📚 References & Inspirations

- **Cultural & Narrative**: *Bhagavad Gita*, *Kurukshetra: The Great War of Mahabharata*, B.R. Chopra's *Mahabharat*
- **Game Design Inspirations**: *Undertale*, *Pokémon Sapphire*, *Clair Obscur: Expedition 33*, *Persona 3 Reload*, *Dragon Ball Z: Budokai 3*
- **Tools**: Visual Studio, Aseprite, Adobe Illustrator, docsGL

---

## 📄 License

Licensed under the [MIT License](LICENSE).
