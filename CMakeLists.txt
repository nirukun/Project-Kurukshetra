cmake_minimum_required(VERSION 3.20)
project(kurukshetra LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(ENGINE_SOURCES
    animation.cpp
    camera.cpp
    common.cpp
    error.cpp
    ibo.cpp
    input.cpp
    renderer.cpp
    shader.cpp
    subtexture.cpp
    texture.cpp
    vao.cpp
    vbo.cpp
    video.cpp
    window.cpp
)

set(THIRD_PARTY_SOURCES
    dependencies/includes/glad/glad.c
    dependencies/includes/glm/detail/glm.cpp
    dependencies/includes/imgui/imgui.cpp
    dependencies/includes/imgui/imgui_demo.cpp
    dependencies/includes/imgui/imgui_draw.cpp
    dependencies/includes/imgui/imgui_impl_glfw.cpp
    dependencies/includes/imgui/imgui_impl_opengl3.cpp
    dependencies/includes/imgui/imgui_tables.cpp
    dependencies/includes/imgui/imgui_widgets.cpp
    dependencies/includes/stb_image/stb_image.cpp
)

add_library(kurukshetra_core STATIC
    ${ENGINE_SOURCES}
    ${THIRD_PARTY_SOURCES}
)

target_include_directories(kurukshetra_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/includes
    ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/lib
)

target_link_directories(kurukshetra_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/lib
    ${CMAKE_CURRENT_SOURCE_DIR}/dependencies/lib/vlc
)

target_link_libraries(kurukshetra_core PUBLIC
    glfw3
    libvlc
    libvlccore
    opengl32
    user32
    gdi32
    shell32
)

add_executable(kurukshetra application.cpp)
target_link_libraries(kurukshetra PRIVATE kurukshetra_core)
