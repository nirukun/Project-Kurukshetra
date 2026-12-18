#include "headers/input.h"

namespace kurukshetra
{
    bool Input::is_key_pressed(GLFWwindow* window, int key)
    {
        if (window == nullptr)
        {
            return false;
        }
        const int state = glfwGetKey(window, key);
        return state == GLFW_PRESS || state == GLFW_REPEAT;
    }

    bool Input::is_mouse_button_pressed(GLFWwindow* window, int button)
    {
        if (window == nullptr)
        {
            return false;
        }
        return glfwGetMouseButton(window, button) == GLFW_PRESS;
    }

    glm::vec2 Input::get_mouse_position(GLFWwindow* window)
    {
        if (window == nullptr)
        {
            return { 0.0f, 0.0f };
        }
        double xpos = 0.0;
        double ypos = 0.0;
        glfwGetCursorPos(window, &xpos, &ypos);
        return { static_cast<float>(xpos), static_cast<float>(ypos) };
    }
} // namespace kurukshetra
