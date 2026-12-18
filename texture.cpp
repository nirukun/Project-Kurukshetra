#include "headers/texture.h"
#include "headers/log.h"

Texture::Texture(const std::string& file_name, int slot)
    : slot(slot)
{
    stbi_set_flip_vertically_on_load(1);
    unsigned char* data = stbi_load(file_name.c_str(), &width, &height, &channels, 4);

    if (!data)
    {
        LOG_ERROR("Failed to load texture '" << file_name << "': " << stbi_failure_reason());
        MY_ASSERT(false);
        return;
    }

    GLcall(glGenTextures(1, &texture_id));
    GLcall(glActiveTexture(GL_TEXTURE0 + slot));
    GLcall(glBindTexture(GL_TEXTURE_2D, texture_id));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));
    GLcall(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data));
    GLcall(glGenerateMipmap(GL_TEXTURE_2D));
    stbi_image_free(data);

    GLcall(glEnable(GL_BLEND));
    GLcall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));
}

Texture::Texture(int width_of_image, int height_of_image, int channels_in_image, int slot)
    : height(height_of_image), width(width_of_image), channels(channels_in_image), slot(slot)
{
    GLcall(glGenTextures(1, &texture_id));
    GLcall(glActiveTexture(GL_TEXTURE0 + slot));
    GLcall(glBindTexture(GL_TEXTURE_2D, texture_id));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));
    GLcall(glTexImage2D(GL_TEXTURE_2D, 0, GL_BGRA, width, height, 0, GL_BGRA, GL_UNSIGNED_BYTE, nullptr));
}

void Texture::update_texture(const unsigned char* data, int target_slot)
{
    if (data == nullptr)
    {
        return;
    }

    GLcall(glActiveTexture(GL_TEXTURE0 + target_slot));
    GLcall(glBindTexture(GL_TEXTURE_2D, texture_id));
    GLcall(glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_BGRA, GL_UNSIGNED_BYTE, data));
}

void Texture::add_texture(const std::string& file_name, int target_slot)
{
    unsigned char* data = stbi_load(file_name.c_str(), &width, &height, &channels, 4);

    if (!data)
    {
        LOG_ERROR("Failed to load texture '" << file_name << "': " << stbi_failure_reason());
        MY_ASSERT(false);
        return;
    }

    GLcall(glGenTextures(1, &texture_id));
    GLcall(glActiveTexture(GL_TEXTURE0 + target_slot));
    GLcall(glBindTexture(GL_TEXTURE_2D, texture_id));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE));
    GLcall(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE));
    GLcall(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data));
    GLcall(glGenerateMipmap(GL_TEXTURE_2D));
    stbi_image_free(data);

    GLcall(glBindTexture(GL_TEXTURE_2D, 0));
    GLcall(glEnable(GL_BLEND));
    GLcall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));
}

void Texture::bind()
{
    GLcall(glActiveTexture(GL_TEXTURE0 + slot));
    GLcall(glBindTexture(GL_TEXTURE_2D, texture_id));
}

void Texture::unbind() const
{
    GLcall(glBindTexture(GL_TEXTURE_2D, 0));
}

Texture::~Texture()
{
    GLcall(glDeleteTextures(1, &texture_id));
}
