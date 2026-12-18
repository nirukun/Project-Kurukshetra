#pragma once

#include <glm/glm.hpp>

#include <array>
#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>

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

    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<Ibo> m_ibo;
    std::unique_ptr<Shader> m_shader;
    std::unique_ptr<Vao> m_vao;
    std::unique_ptr<Vbo> m_vbo;
    std::unique_ptr<Window> m_window;

    std::unique_ptr<Vertex[]> m_buffer_base;
    Vertex* m_buffer_ptr = nullptr;
    std::unique_ptr<unsigned int[]> m_ibo_buffer;
    std::size_t m_quad_count = 0;

    int texture_counter = 1;
    std::array<std::unique_ptr<Texture>, MaxTextureSlots> m_texture;
    std::array<int, MaxTextureSlots> m_texture_slot{};
    std::unordered_map<std::string, int> m_texture_cache;

    int m_width = 0;
    int m_height = 0;

    void start_batch();
    void push_quad_vertices(
        const glm::vec2& p0,
        const glm::vec2& p1,
        const glm::vec2& p2,
        const glm::vec2& p3,
        const glm::vec4& color,
        const glm::vec4& uv,
        int texture_no);

public:
    Renderer2D(int width, int height, const char* name);
    ~Renderer2D() = default;

    Renderer2D(const Renderer2D&) = delete;
    Renderer2D& operator=(const Renderer2D&) = delete;

    void set_shader(const std::string& name_of_the_shader);
    void set_shader(const std::string& name_of_the_shader, int fragment_shader_sampler_count);
    int set_texture(const std::string& name_of_the_texture);
    int set_texture(int width, int height);
    void update_texture(const unsigned char* data, int slot);
    void set_colors(float r, float g, float b, float a) { m_window->setcolors(r, g, b, a); }
    void set_sampler_array(const std::string& name_of_sampler);
    inline void set_sampler(const std::string& name_of_uniform, int sampler_count, int* sampler_array);
    void set_background(float texture_slot);

    Texture* get_texture_address(int slot) const { return m_texture[slot].get(); }

    void update_camera(glm::vec3 position);
    void Begin_Scene(int texture_slot);
    void draw_quad(glm::vec2 left_bottom_corner, glm::vec2 right_top_corner, glm::vec4 r_g_b_values, glm::vec4 texture_coordinates, int texture_no);
    void draw_quad(glm::vec2 position, glm::vec2 size, float rotation_radians, glm::vec4 r_g_b_values, glm::vec4 texture_coordinates, int texture_no);
    void draw_quad(glm::vec2 left_bottom_corner, glm::vec2 right_top_corner, glm::vec3 r_g_b_values, Vertex* structure_batao);
    void draw_rect(glm::vec2 min_corner, glm::vec2 max_corner, glm::vec4 color, float thickness = 2.0f);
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
