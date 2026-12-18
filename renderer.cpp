#include "headers/renderer.h"
#include "headers/log.h"

#include <cmath>
#include <cstdint>

namespace
{
    constexpr int OpenGLMajorVersion = 3;
    constexpr int OpenGLMinorVersion = 3;
} // namespace

void Renderer2D::start_batch()
{
    m_buffer_ptr = m_buffer_base.get();
    m_quad_count = 0;
}

void Renderer2D::push_quad_vertices(
    const glm::vec2& p0,
    const glm::vec2& p1,
    const glm::vec2& p2,
    const glm::vec2& p3,
    const glm::vec4& color,
    const glm::vec4& uv,
    int texture_no)
{
    if (m_quad_count >= MaxQuadCount)
    {
        Flush();
        start_batch();
    }

    const float tex_index = static_cast<float>(texture_no);

    m_buffer_ptr->coordinate = p0;
    m_buffer_ptr->rgba_value = color;
    m_buffer_ptr->texture_coordinates = { uv.x, uv.y };
    m_buffer_ptr->texture_index = tex_index;
    m_buffer_ptr++;

    m_buffer_ptr->coordinate = p1;
    m_buffer_ptr->rgba_value = color;
    m_buffer_ptr->texture_coordinates = { uv.z, uv.y };
    m_buffer_ptr->texture_index = tex_index;
    m_buffer_ptr++;

    m_buffer_ptr->coordinate = p2;
    m_buffer_ptr->rgba_value = color;
    m_buffer_ptr->texture_coordinates = { uv.z, uv.a };
    m_buffer_ptr->texture_index = tex_index;
    m_buffer_ptr++;

    m_buffer_ptr->coordinate = p3;
    m_buffer_ptr->rgba_value = color;
    m_buffer_ptr->texture_coordinates = { uv.x, uv.a };
    m_buffer_ptr->texture_index = tex_index;
    m_buffer_ptr++;

    m_quad_count++;
}

Renderer2D::Renderer2D(int width, int height, const char* name)
    : m_buffer_base(std::make_unique<Vertex[]>(MaxVertexCount))
    , m_ibo_buffer(std::make_unique<unsigned int[]>(MaxIndexCount))
    , m_width(width)
    , m_height(height)
{
    m_buffer_ptr = m_buffer_base.get();
    m_window = std::make_unique<Window>(width, height, name, OpenGLMajorVersion, OpenGLMinorVersion);
    gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));

    if (!m_window->checkwindow())
    {
        LOG_ERROR("Renderer2D failed to initialize window");
        MY_ASSERT(false);
        return;
    }

    for (std::size_t i = 0; i < MaxTextureSlots; i++)
    {
        m_texture_slot[i] = static_cast<int>(i);
    }

    unsigned int offset = 0;
    for (std::size_t i = 0; i < MaxIndexCount; i += 6)
    {
        m_ibo_buffer[i + 0] = offset + 0;
        m_ibo_buffer[i + 1] = offset + 1;
        m_ibo_buffer[i + 2] = offset + 2;
        m_ibo_buffer[i + 3] = offset + 2;
        m_ibo_buffer[i + 4] = offset + 3;
        m_ibo_buffer[i + 5] = offset + 0;
        offset += 4;
    }

    m_vao = std::make_unique<Vao>();
    m_vbo = std::make_unique<Vbo>(static_cast<int>(sizeof(Vertex) * MaxVertexCount));
    m_ibo = std::make_unique<Ibo>(m_ibo_buffer.get(), static_cast<int>(MaxIndexCount * sizeof(unsigned int)));

    m_vao->loaddata(0, 2, FloatsPerVertex, 0, false);
    m_vao->loaddata(1, 4, FloatsPerVertex, 2, false);
    m_vao->loaddata(2, 2, FloatsPerVertex, 6, false);
    m_vao->loaddata(3, 1, FloatsPerVertex, 8, false);
    m_vbo->unbind();
}

void Renderer2D::set_shader(const std::string& name_of_the_shader)
{
    m_shader = std::make_unique<Shader>(name_of_the_shader);
    m_shader->use();
    m_shader->setsampler("text", 0);
    set_camera();
    glm::mat4 vp = m_camera->view_projection_matrix();
    m_shader->setsamplermatrix("view_projection", vp);
}

void Renderer2D::set_shader(const std::string& name_of_the_shader, int /*fragment_shader_sampler_count*/)
{
    m_shader = std::make_unique<Shader>(name_of_the_shader);
    m_shader->use();
    set_camera();
    glm::mat4 vp = m_camera->view_projection_matrix();
    m_shader->setsamplermatrix("view_projection", vp);
}

inline void Renderer2D::set_sampler(const std::string& name_of_uniform, int sampler_count, int* sampler_array)
{
    m_shader->setsamplerarray(name_of_uniform, sampler_count, sampler_array);
}

void Renderer2D::set_background(float texture_slot)
{
    const float height = static_cast<float>(m_window->get_height());
    const float width = static_cast<float>(m_window->get_width());
    fill_vbo_data({ 0.0f, 0.0f }, { width, height }, { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 1.0f, 0.0f }, static_cast<int>(texture_slot));
}

int Renderer2D::set_texture(const std::string& location_of_the_texture)
{
    const auto it = m_texture_cache.find(location_of_the_texture);
    if (it != m_texture_cache.end())
    {
        return it->second;
    }

    if (texture_counter >= static_cast<int>(MaxTextureSlots))
    {
        LOG_ERROR("Maximum texture slots (" << MaxTextureSlots << ") exceeded; cannot load: " << location_of_the_texture);
        return -1;
    }

    const int slot = texture_counter;
    m_texture[slot] = std::make_unique<Texture>(location_of_the_texture, slot);
    m_texture[slot]->bind();
    m_texture_cache[location_of_the_texture] = slot;
    texture_counter++;
    return slot;
}

int Renderer2D::set_texture(int width, int height)
{
    if (texture_counter >= static_cast<int>(MaxTextureSlots))
    {
        LOG_ERROR("Maximum texture slots (" << MaxTextureSlots << ") exceeded; cannot allocate dynamic texture");
        return -1;
    }

    const int slot = texture_counter;
    m_texture[slot] = std::make_unique<Texture>(width, height, 4, slot);
    m_texture[slot]->bind();
    texture_counter++;
    return slot;
}

void Renderer2D::update_texture(const unsigned char* data, int slot)
{
    if (slot <= 0 || slot >= texture_counter || !m_texture[slot])
    {
        return;
    }
    m_texture[slot]->update_texture(data, slot);
}

void Renderer2D::set_camera()
{
    m_camera = std::make_unique<Camera>(static_cast<float>(m_width), static_cast<float>(m_height));
}

void Renderer2D::update_camera(glm::vec3 position)
{
    m_camera->viewmatrix(position);
    m_shader->use();
    glm::mat4 vp = m_camera->view_projection_matrix();
    m_shader->setsamplermatrix("view_projection", vp);
}

void Renderer2D::Begin_Scene(int /*texture_slot*/)
{
    if (m_window->consume_resized() && m_camera && m_shader)
    {
        m_width = m_window->get_width();
        m_height = m_window->get_height();
        m_camera->set_projection(static_cast<float>(m_width), static_cast<float>(m_height));
        glm::mat4 vp = m_camera->view_projection_matrix();
        m_shader->setsamplermatrix("view_projection", vp);
    }

    start_batch();
}

void Renderer2D::draw_quad(glm::vec2 left_bottom_corner, glm::vec2 right_top_corner, glm::vec4 r_g_b_values, glm::vec4 texture_coordinates, int texture_no)
{
    fill_vbo_data(left_bottom_corner, right_top_corner, r_g_b_values, texture_coordinates, texture_no);
}

void Renderer2D::draw_quad(glm::vec2 position, glm::vec2 size, float rotation_radians, glm::vec4 r_g_b_values, glm::vec4 texture_coordinates, int texture_no)
{
    const float half_w = size.x * 0.5f;
    const float half_h = size.y * 0.5f;
    const glm::vec2 center{ position.x + half_w, position.y + half_h };

    const float c = std::cos(rotation_radians);
    const float s = std::sin(rotation_radians);

    auto rotate_point = [&](float lx, float ly) -> glm::vec2
    {
        return { center.x + (lx * c - ly * s), center.y + (lx * s + ly * c) };
    };

    const glm::vec2 p0 = rotate_point(-half_w, -half_h);
    const glm::vec2 p1 = rotate_point(half_w, -half_h);
    const glm::vec2 p2 = rotate_point(half_w, half_h);
    const glm::vec2 p3 = rotate_point(-half_w, half_h);

    push_quad_vertices(p0, p1, p2, p3, r_g_b_values, texture_coordinates, texture_no);
}

void Renderer2D::draw_rect(glm::vec2 min_corner, glm::vec2 max_corner, glm::vec4 color, float thickness)
{
    const glm::vec4 uv{ 0.0f, 0.0f, 1.0f, 1.0f };
    // Bottom edge
    fill_vbo_data({ min_corner.x, min_corner.y }, { max_corner.x, min_corner.y + thickness }, color, uv, 0);
    // Top edge
    fill_vbo_data({ min_corner.x, max_corner.y - thickness }, { max_corner.x, max_corner.y }, color, uv, 0);
    // Left edge
    fill_vbo_data({ min_corner.x, min_corner.y }, { min_corner.x + thickness, max_corner.y }, color, uv, 0);
    // Right edge
    fill_vbo_data({ max_corner.x - thickness, min_corner.y }, { max_corner.x, max_corner.y }, color, uv, 0);
}

void Renderer2D::set_sampler_array(const std::string& name_of_sampler)
{
    m_shader->setsamplerarray(name_of_sampler, static_cast<int>(MaxTextureSlots), m_texture_slot.data());
}

void Renderer2D::draw_quad(glm::vec2 left_bottom_corner, glm::vec2 right_top_corner, glm::vec3 r_g_b_values, Vertex* structure_batao)
{
    structure_batao[0].coordinate = { left_bottom_corner.x, left_bottom_corner.y };
    structure_batao[0].rgba_value = glm::vec4(r_g_b_values, 1.0f);
    structure_batao[0].texture_coordinates = glm::vec2(0.0f, 0.0f);
    structure_batao[0].texture_index = 0.0f;

    structure_batao[1].coordinate = { right_top_corner.x, left_bottom_corner.y };
    structure_batao[1].rgba_value = glm::vec4(r_g_b_values, 1.0f);
    structure_batao[1].texture_coordinates = glm::vec2(1.0f, 0.0f);
    structure_batao[1].texture_index = 0.0f;

    structure_batao[2].coordinate = { right_top_corner.x, right_top_corner.y };
    structure_batao[2].rgba_value = glm::vec4(r_g_b_values, 1.0f);
    structure_batao[2].texture_coordinates = glm::vec2(1.0f, 1.0f);
    structure_batao[2].texture_index = 0.0f;

    structure_batao[3].coordinate = { left_bottom_corner.x, right_top_corner.y };
    structure_batao[3].rgba_value = glm::vec4(r_g_b_values, 1.0f);
    structure_batao[3].texture_coordinates = glm::vec2(0.0f, 1.0f);
    structure_batao[3].texture_index = 0.0f;
}

void Renderer2D::fill_vbo_data(glm::vec2 left_bottom_corner, glm::vec2 right_top_corner, glm::vec4 r_g_b_values, glm::vec4 texture_coordinates, int texture_no)
{
    push_quad_vertices(
        { left_bottom_corner.x, left_bottom_corner.y },
        { right_top_corner.x, left_bottom_corner.y },
        { right_top_corner.x, right_top_corner.y },
        { left_bottom_corner.x, right_top_corner.y },
        r_g_b_values,
        texture_coordinates,
        texture_no);
}

void Renderer2D::End_Scene()
{
    Flush();
    m_window->swapbuffer();
    glfwPollEvents();
}

void Renderer2D::Flush()
{
    const uint32_t size = static_cast<uint32_t>(reinterpret_cast<uint8_t*>(m_buffer_ptr) - reinterpret_cast<uint8_t*>(m_buffer_base.get()));
    if (size == 0)
    {
        return;
    }

    const uint32_t indices = static_cast<uint32_t>(m_quad_count * 6);
    m_vbo->subdata(m_buffer_base.get(), static_cast<int>(size / sizeof(Vertex)));
    m_shader->use();
    m_vao->bind();

    for (int i = 1; i < texture_counter; i++)
    {
        if (m_texture[i])
        {
            m_texture[i]->bind();
        }
    }

    GLcall(glDrawElements(GL_TRIANGLES, indices, GL_UNSIGNED_INT, nullptr));
}
