#pragma once

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

namespace kurukshetra
{
    class Input
    {
    public:
        static bool is_key_pressed(GLFWwindow* window, int key);
        static bool is_mouse_button_pressed(GLFWwindow* window, int button);
        static glm::vec2 get_mouse_position(GLFWwindow* window);
    };
} // namespace kurukshetra
