#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

class Window
{
private:
    const char* name = "window";
    GLFWwindow* myWindow = nullptr;
    int major = 0;
    int minor = 0;
    int height = 0;
    int width = 0;
    bool resized = false;

    static void framebuffer_size_callback(GLFWwindow* win, int new_width, int new_height);

public:
    Window() = default;
    Window(int width, int height, const char* name, int major, int minor);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    GLFWwindow* windowadd() const { return myWindow; }
    int get_height() const { return height; }
    int get_width() const { return width; }
    bool consume_resized()
    {
        const bool was_resized = resized;
        resized = false;
        return was_resized;
    }

    void context();
    bool iswindowclose() const;
    void swapbuffer();
    bool checkwindow();
    void setcolors(float r, float g, float b, float a);
};
