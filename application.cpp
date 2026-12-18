#include "headers/application.h"
#include "headers/input.h"
#include "headers/log.h"
#include "headers/time.h"

#include <imgui/imgui.h>

namespace kurukshetra
{
    int run_application(const ApplicationConfig& config)
    {
        VideoPlayer video_player;
        LOG_INFO("Initializing video player...");
        bool has_video = video_player.initialize();
        if (has_video)
        {
            if (video_player.load_media("resources/videos/video.mp4"))
            {
                if (!video_player.play())
                {
                    LOG_WARN("Video playback could not be started");
                    has_video = false;
                }
            }
            else
            {
                LOG_WARN("Video media could not be loaded; falling back to static background");
                has_video = false;
            }
        }

        LOG_INFO("Initializing Renderer2D...");
        Renderer2D renderer(config.width, config.height, config.title.c_str());
        renderer.set_shader("resources/shaders/default.shader");
        const int bheem_slot = renderer.set_texture("resources/textures/ideal_bheem.png");
        const int dur_slot = renderer.set_texture("resources/textures/dur.png");
        const int bg_slot = renderer.set_texture("resources/textures/kuruksetra backgrouknd v1.png");

        int video_slot = -1;
        if (has_video && video_player.get_video_width() > 0 && video_player.get_video_height() > 0)
        {
            video_slot = renderer.set_texture(video_player.get_video_width(), video_player.get_video_height());
        }

        renderer.set_sampler_array("text");
        renderer.vsync(config.vsync ? 1 : 0);

        Animation idle_anim(renderer.get_texture_address(bheem_slot), 1, 0.095f, { 372.0f, 530.0f }, true, true);
        for (int i = 0; i < 6; i++)
        {
            idle_anim.push({ 0.0f, static_cast<float>(i) });
        }

        Animation secondary_anim(renderer.get_texture_address(dur_slot), 9, 0.095f, { 92.0f, 91.0f }, false, false, true);

        float clear_color[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        Clock clock;

        while (!renderer.is_window_closed())
        {
            const float delta_time = clock.tick();
            idle_anim.update(delta_time);
            secondary_anim.update(delta_time);

            renderer.set_colors(clear_color[0], clear_color[1], clear_color[2], clear_color[3]);
            renderer.Begin_Scene(0);

            if (video_slot > 0 && video_player.get_video_buffer() != nullptr)
            {
                renderer.update_texture(video_player.get_video_buffer(), video_slot);
                renderer.set_background(static_cast<float>(video_slot));
            }
            else if (bg_slot > 0)
            {
                renderer.set_background(static_cast<float>(bg_slot));
            }

            renderer.draw_quad(
                { 100.0f, 60.0f },
                { 300.0f, 300.0f },
                { 1.0f, 1.0f, 1.0f, 1.0f },
                idle_anim.get_current_frame(),
                bheem_slot);

            renderer.draw_quad(
                { 800.0f, 60.0f },
                { 1030.0f, 310.0f },
                { 1.0f, 1.0f, 1.0f, 1.0f },
                secondary_anim.get_current_frame(),
                dur_slot);

            ImGui::Begin("Engine Stats");
            const ImGuiIO& io = ImGui::GetIO();
            ImGui::Text("FPS: %.1f", io.Framerate);
            ImGui::Text("Frame Time: %.3f ms", delta_time * 1000.0f);
            ImGui::ColorEdit4("Clear Color", clear_color);
            ImGui::End();

            renderer.End_Scene();

            if (config.single_frame_smoke_test)
            {
                LOG_INFO("Smoke test frame rendered successfully");
                return 0;
            }
        }

        return 0;
    }
} // namespace kurukshetra

int main(int argc, char** argv)
{
    kurukshetra::ApplicationConfig config;
    for (int i = 1; i < argc; i++)
    {
        if (std::string(argv[i]) == "--smoke-test")
        {
            config.single_frame_smoke_test = true;
        }
    }

    return kurukshetra::run_application(config);
}
