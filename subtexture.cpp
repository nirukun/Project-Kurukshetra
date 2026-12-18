#include "headers/subtexture.h"
#include "headers/error.h"
#include "headers/log.h"

void Subtexture::set_coordinates(glm::vec4 coords)
{
    this->coordinates = coords;
}

glm::vec4 Subtexture::texturecoordinates(glm::vec2 indices, float tile_width, float tile_height, float sheetwidth, float sheetheight)
{
    if (sheetwidth == 0.0f || sheetheight == 0.0f)
    {
        LOG_ERROR("Invalid sprite sheet dimensions (" << sheetwidth << "x" << sheetheight << ")");
        MY_ASSERT(false);
        return coordinates;
    }

    const float min_x = indices.x * tile_width;
    const float min_y = indices.y * tile_height;
    const float max_x = (indices.x + 1.0f) * tile_width;
    const float max_y = (indices.y + 1.0f) * tile_height;

    coordinates.x = min_x / sheetwidth;
    coordinates.y = min_y / sheetheight;
    coordinates.z = max_x / sheetwidth;
    coordinates.a = max_y / sheetheight;

    return coordinates;
}
