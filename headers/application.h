#pragma once

#include <string>

#include "animation.h"
#include "renderer.h"
#include "video.h"

namespace kurukshetra
{
    struct ApplicationConfig
    {
        int width = 1280;
        int height = 720;
        std::string title = "Kurukshetra Engine";
        bool vsync = true;
        bool single_frame_smoke_test = false;
    };

    int run_application(const ApplicationConfig& config);
} // namespace kurukshetra
