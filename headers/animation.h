#pragma once

#include <glm/glm.hpp>

#include <vector>

#include "subtexture.h"
#include "texture.h"

class Animation
{
private:
    bool is_looping{ true };
    bool ping_pong_animation{ false };
    bool backward_direction{ false };
    bool full_image{ false };
    int current_frame{ 0 };
    int no_of_frame_rows{ 0 };
    float frame_duration{ 0.0f };
    float time_lapsed{ 0.0f };
    float delta_time{ 0.0f };
    Texture* l_texture{ nullptr };
    Subtexture subtexture2d;
    glm::vec2 tile_size{ 0.0f, 0.0f };
    glm::vec2 texture_size{ 0.0f, 0.0f };
    glm::vec4 section_size{ 0.0f, 0.0f, 0.0f, 0.0f };
    std::vector<Subtexture> frames;

protected:
    glm::vec4 get_section_size() const { return section_size; }

public:
    Animation() = default;

    Animation(
        Texture* texture_object,
        int total_no_of_frame_rows,
        float frame_delay,
        glm::vec2 tile_dimensions,
        bool is_walking = true,
        bool ping_pong_motion = false,
        bool full_texture = false)
        : is_looping(is_walking)
        , ping_pong_animation(ping_pong_motion)
        , full_image(full_texture)
        , no_of_frame_rows(total_no_of_frame_rows)
        , frame_duration(frame_delay)
        , l_texture(texture_object)
        , tile_size(tile_dimensions)
    {
        if (l_texture != nullptr)
        {
            texture_size.x = l_texture->getwidth();
            texture_size.y = l_texture->getheight();
        }
        if (full_texture)
        {
            set_coordinates(tile_size);
        }
    }

    void update(float delta_timee);
    void push(glm::vec2 indices);

    void set_coordinates(glm::vec2 /*coordinates*/)
    {
        push({ 0.0f, 0.0f });
        frames[0].set_coordinates({ 0.0f, 0.0f, 1.0f, 1.0f });
    }

    void change_frame_delay(float duration) { this->frame_duration = duration; }

    glm::vec4 get_current_frame() const;
};
