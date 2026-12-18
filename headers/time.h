#pragma once

#include <GLFW/glfw3.h>

namespace kurukshetra
{
    class Clock
    {
    private:
        double last_time = 0.0;
        float delta_time = 0.0f;

    public:
        Clock()
            : last_time(glfwGetTime())
        {
        }

        float tick()
        {
            const double now = glfwGetTime();
            delta_time = static_cast<float>(now - last_time);
            last_time = now;
            return delta_time;
        }

        float get_delta_time() const { return delta_time; }
        double get_elapsed_seconds() const { return glfwGetTime(); }
    };
} // namespace kurukshetra
