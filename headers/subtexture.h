#pragma once

#include <glm/glm.hpp>

class Subtexture
{
private:
    glm::vec4 coordinates;

public:
    Subtexture(glm::vec4 coordinate = { 0.0f, 0.0f, 0.0f, 0.0f })
        : coordinates(coordinate)
    {
    }

    void set_coordinates(glm::vec4 coords);
    glm::vec4 texturecoordinates(glm::vec2 indices, float tile_width, float tile_height, float sheetwidth, float sheetheight);
    glm::vec4 get_coordinates() const { return coordinates; }
};
