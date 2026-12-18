#pragma once

#include <glm/glm.hpp>

#include <cstddef>
#include <string>

#include "animation.h"
#include "camera.h"
#include "common.h"
#include "error.h"
#include "ibo.h"
#include "shader.h"
#include "subtexture.h"
#include "texture.h"
#include "vao.h"
#include "vbo.h"
#include "window.h"

class Renderer2D
{
private:
    static constexpr std::size_t MaxQuadCount = 1000;
    static constexpr std::size_t MaxVertexCount = MaxQuadCount * 4;
    static constexpr std::size_t MaxIndexCount = MaxQuadCount * 6;
    static constexpr std::size_t MaxTextureSlots = 32;
    static constexpr int FloatsPerVertex = 9;

    glm::mat4 viewprojectionmatrix{ 1.0f };

    Camera* m_camera = nullptr;
    Ibo* m_ibo = nullptr;
    Shader* m_shader = nullptr;
    Vao* m_vao = nullptr;
    Vbo* m_vbo = nullptr;
    Window* m_window = nullptr;

    Vertex* m_buffer_base = new Vertex[MaxVertexCount];
    Vertex* m_buffer_ptr = m_buffer_base;
    unsigned int* m_ibo_buffer = new unsigned int[MaxIndexCount];

    int texture_counter = 1;
    Texture* m_texture[MaxTextureSlots]{};
    int m_texture_slot[MaxTextureSlots]{};

    int m_width = 0;
    int m_height = 0;

    void start_batch();

public:
    Renderer2D(int width, int height, const char* name);
    ~Renderer2D();

    void set_shader(const std::string& name_of_the_shader);
    void set_shader(const std::string& name_of_the_shader, int fragment_shader_sampler_count);
    void set_texture(const std::string& name_of_the_texture);
    void set_texture(int width, int height);
    void update_texure(const unsigned char* data, int slot);
    void set_colors(float r, float g, float b, float a) { m_window->setcolors(r, g, b, a); }
    void set_sampler_array(const std::string& name_of_sampler);
    inline void set_sampler(const std::string& name_of_uniform, int sampler_count, int* sampler_array);
    void set_backgroud(float texture_slot);

    Texture* get_texture_address(int slot) { return m_texture[slot]; }

    void update_camera(glm::vec3 position);
    void Begin_Scene(int texture_slot);
    void draw_quad(glm::vec2 left_bottom_corner, glm::vec2 right_top_corner, glm::vec4 r_g_b_values, glm::vec4 texture_coordinates, int texture_no);
    void draw_quad(glm::vec2 left_bottom_corner, glm::vec2 right_top_corner, glm::vec3 r_g_b_values, Vertex* structure_batao);
    void set_camera();
    void End_Scene();
    void Flush();

    void vsync(int enabled) { glfwSwapInterval(enabled); }
    bool is_window_closed() const { return m_window->iswindowclose(); }
    GLFWwindow* window_address() const { return m_window->windowadd(); }

    void bindvao() { m_vao->bind(); }
    void bind_texture(int slot) { m_texture[slot]->bind(); }
    void bind_shader() { m_shader->use(); }
    void fill_vbo_data(glm::vec2 left_bottom_corner, glm::vec2 right_top_corner, glm::vec4 r_g_b_values, glm::vec4 texture_coordinates, int texture_no);
};
