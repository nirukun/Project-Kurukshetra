#include "headers/common.h"

void insert(float num, int size, Vertex& v)
{
    const int limit = size / static_cast<int>(sizeof(Vertex));
    for (int i = 0; i < limit; i++)
    {
        v.coordinate = glm::vec2(num);
        v.rgba_value = glm::vec4(num);
        v.texture_coordinates = glm::vec2(num);
        v.texture_index = 0.0f;
    }
}
