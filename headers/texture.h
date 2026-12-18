#pragma once

#include <glad/glad.h>
#include <stb_image/stb_image.h>

#include <string>

#include "error.h"

class Texture
{
private:
    unsigned int texture_id = 0;
    int height = 0;
    int width = 0;
    int channels = 0;
    int slot = -1;

public:
    Texture(const std::string& file_name, int slot);
    Texture(int width_of_image, int height_of_image, int channels_in_image, int slot);
    ~Texture();

    void update_texture(const unsigned char* data, int slot);
    void add_texture(const std::string& file_name, int slot);
    void bind();
    void unbind() const;

    float getheight() const { return static_cast<float>(height); }
    float getwidth() const { return static_cast<float>(width); }
    unsigned int get_texture_id() const { return texture_id; }
};
