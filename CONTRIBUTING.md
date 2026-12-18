# Contributing to Kurukshetra Engine

Thank you for your interest in contributing to the Kurukshetra 2D Engine.

## Code Style

- **File naming**: `snake_case` for source and header files (e.g., `renderer.cpp`, `headers/renderer.h`).
- **Types**: `PascalCase` for classes and structs (`Renderer2D`, `VideoPlayer`, `Vertex`).
- **Formatting**: 4-space indentation, Allman braces, 120-column limit. Run `clang-format` using the repository `.clang-format` before submitting changes.
- **Headers**: All public headers under `headers/` must include `#pragma once` and be self-contained. Never place `using namespace std;` in header files.
- **Logging & Errors**: Route diagnostics through `headers/log.h` (`LOG_INFO`, `LOG_WARN`, `LOG_ERROR`) and OpenGL calls through `GLcall(...)` in `headers/error.h`. Avoid raw `std::cout` in engine sources.

## Building & Testing

1. Open `kurukshetra.sln` in Visual Studio (or build from the command line with MSBuild).
2. Verify `Release|x64` builds cleanly with zero warnings:
   ```powershell
   msbuild kurukshetra.sln /p:Configuration=Release /p:Platform=x64 /m
   ```
3. Run the single-frame smoke test (`kurukshetra.exe --smoke-test`) from the repository root so relative `resources/` paths resolve.

## Pull Requests

- Keep engine changes decoupled from gameplay code.
- Include a concise summary of what changed and how it was verified.
