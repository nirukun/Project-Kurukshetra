# Release Notes — Engine Cleanup & Professionalization

## Summary

This release cleans up the Kurukshetra 2D OpenGL engine codebase, removes non-engine scratch files and unused assets from version control, fixes hardcoded build paths, and adds structured logging and documentation.

## Key Changes

### Engine Sources & Headers
- Added `headers/log.h` (`LOG_INFO`, `LOG_WARN`, `LOG_ERROR`) and routed genuine runtime/OpenGL/shader/texture/video errors through it.
- Added `headers/application.h` and decoupled `application.cpp` and `Renderer2D` from gameplay prototype headers.
- Removed all debug `std::cout` noise, commented-out code blocks, unused includes, and `using namespace std;` directives in headers.
- Normalized buffer filenames (`ibo.*`, `vao.*`, `vbo.*`) to `snake_case` and engine types (`Renderer2D`, `Shader`, `Texture`, `Subtexture`, `Animation`, `Camera`, `Window`, `VideoPlayer`, `Vao`, `Vbo`, `Ibo`, `Vertex`) to `PascalCase`.
- Fixed array deallocation (`delete[] m_buffer_base`, `delete[] m_ibo_buffer`) and texture slot pointer initialization in `Renderer2D`.
- Removed the no-op `stbimplementation.cpp` stub.

### Repository & Build Hygiene
- Renamed `kurukshetra ongoing.sln` to `kurukshetra.sln` and updated `kurukshetra.vcxproj` to use relative `$(ProjectDir)` include paths instead of machine-specific absolute paths.
- Untracked and gitignored `imgui.ini`, `recyclebin/`, `schedule/*.docx`, and `to be tested/`.
- Removed unused placeholder assets from `resources/`.
- Added `README.md`, `LICENSE`, `CONTRIBUTING.md`, `.editorconfig`, `.clang-format`, and `--smoke-test` single-frame verification support.
