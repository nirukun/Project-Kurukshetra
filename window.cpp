#include "headers/window.h"
#include "headers/error.h"
#include "headers/log.h"

void Window::framebuffer_size_callback(GLFWwindow* win, int new_width, int new_height)
{
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(win));
    if (self != nullptr)
    {
        self->width = new_width;
        self->height = new_height;
        self->resized = true;
    }
    glViewport(0, 0, new_width, new_height);
}

Window::Window(int width, int height, const char* name, int major, int minor)
    : name(name), major(major), minor(minor), height(height), width(width)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, major);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, minor);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    myWindow = glfwCreateWindow(width, height, name, nullptr, nullptr);
    glfwMakeContextCurrent(myWindow);
    if (glfwGetCurrentContext() == nullptr)
    {
        LOG_ERROR("Failed to create OpenGL context");
        MY_ASSERT(false);
        return;
    }

    gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));
    glViewport(0, 0, width, height);
    glfwSetWindowUserPointer(myWindow, this);
    glfwSetFramebufferSizeCallback(myWindow, framebuffer_size_callback);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(myWindow, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

Window::~Window()
{
    if (myWindow != nullptr)
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }
    glfwTerminate();
}

void Window::context()
{
    glfwMakeContextCurrent(myWindow);
}

bool Window::iswindowclose() const
{
    return glfwWindowShouldClose(myWindow) != 0;
}

void Window::swapbuffer()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(myWindow);
}

bool Window::checkwindow()
{
    if (!myWindow)
    {
        LOG_ERROR("Failed to open GLFW window");
        glfwTerminate();
        return false;
    }
    return true;
}

void Window::setcolors(float r, float g, float b, float a)
{
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}
