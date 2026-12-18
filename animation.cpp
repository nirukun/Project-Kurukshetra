#include "headers/animation.h"
#include "headers/error.h"
#include "headers/log.h"

void Animation::update(float delta_timee)
{
    delta_time = delta_timee;
    if (frames.empty())
    {
        return;
    }

    time_lapsed += delta_time;

    while (time_lapsed >= frame_duration)
    {
        time_lapsed -= frame_duration;
        current_frame++;

        if (current_frame >= static_cast<int>(frames.size()) || backward_direction)
        {
            if (current_frame < 2)
            {
                backward_direction = false;
            }
            else
            {
                backward_direction = true;
            }

            if (is_looping)
            {
                if (ping_pong_animation)
                {
                    if (backward_direction)
                    {
                        current_frame -= 2;
                    }
                    else
                    {
                        continue;
                    }
                }
                else
                {
                    current_frame = 0;
                }
            }
            else
            {
                current_frame = static_cast<int>(frames.size()) - 1;
            }
        }
        else if (current_frame >= static_cast<int>(frames.size()) && !is_looping)
        {
            current_frame = static_cast<int>(frames.size()) - 1;
        }

        if (current_frame < 0)
        {
            current_frame = 0;
        }
    }
}

void Animation::push(glm::vec2 indices)
{
    if (no_of_frame_rows < static_cast<int>(indices.x))
    {
        LOG_ERROR("Frame row index (" << indices.x << ") exceeds configured row count (" << no_of_frame_rows << ")");
        MY_ASSERT(false);
        return;
    }

    frames.push_back(subtexture2d.texturecoordinates(
        { indices.y, (static_cast<float>(no_of_frame_rows) - indices.x) - 1.0f },
        tile_size.x,
        tile_size.y,
        texture_size.x,
        texture_size.y));
}

glm::vec4 Animation::get_current_frame() const
{
    if (frames.empty())
    {
        return { 0.0f, 0.0f, 1.0f, 1.0f };
    }

    return frames[current_frame].get_coordinates();
}
