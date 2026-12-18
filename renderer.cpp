#include "headers/renderer.h"
#include "headers/log.h"

#include <cstdint>

namespace
{
    constexpr int OpenGLMajorVersion = 3;
    constexpr int OpenGLMinorVersion = 3;
} // namespace

void Renderer2D::start_batch()
{
    m_buffer_ptr = m_buffer_base;
}

Renderer2D::Renderer2D(int width, int height, const char* name)
    : m_width(width), m_height(height)
{
    m_window = new Window(width, height, name, OpenGLMajorVersion, OpenGLMinorVersion);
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

    m_vao = new Vao();
    m_vbo = new Vbo(static_cast<int>(sizeof(Vertex) * MaxVertexCount));
    m_ibo = new Ibo(m_ibo_buffer, static_cast<int>(MaxIndexCount));

    m_vao->loaddata(0, 2, FloatsPerVertex, 0, false);
    m_vao->loaddata(1, 4, FloatsPerVertex, 2, false);
    m_vao->loaddata(2, 2, FloatsPerVertex, 6, false);
    m_vao->loaddata(3, 1, FloatsPerVertex, 8, false);
    m_vbo->unbind();
}

void Renderer2D::set_shader(const std::string& name_of_the_shader)
{
    m_shader = new Shader(name_of_the_shader);
    m_shader->use();
    m_shader->setsampler("text", 0);
    set_camera();
    glm::mat4 vp = m_camera->view_projection_matrix();
    m_shader->setsamplermatrix("view_projection", vp);
}

void Renderer2D::set_shader(const std::string& name_of_the_shader, int /*fragment_shader_sampler_count*/)
{
    m_shader = new Shader(name_of_the_shader);
    m_shader->use();
    set_camera();
    glm::mat4 vp = m_camera->view_projection_matrix();
    m_shader->setsamplermatrix("view_projection", vp);
}

inline void Renderer2D::set_sampler(const std::string& name_of_uniform, int sampler_count, int* sampler_array)
{
    m_shader->setsamplerarray(name_of_uniform, sampler_count, sampler_array);
}

void Renderer2D::set_backgroud(float texture_slot)
{
    const float height = static_cast<float>(m_window->get_height());
    const float width = static_cast<float>(m_window->get_width());
    fill_vbo_data({ 0.0f, 0.0f }, { width, height }, { 0.0f, 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 1.0f, 0.0f }, static_cast<int>(texture_slot));
}

void Renderer2D::set_texture(const std::string& location_of_the_texture)
{
    m_texture[texture_counter] = new Texture(location_of_the_texture, texture_counter);
    m_texture[texture_counter++]->bind();
}

void Renderer2D::set_texture(int width, int height)
{
    m_texture[texture_counter] = new Texture(width, height, 4, texture_counter);
    m_texture[texture_counter++]->bind();
}

void Renderer2D::update_texure(const unsigned char* data, int slot)
{
    m_texture[slot]->update_texture(data, slot);
}

void Renderer2D::set_camera()
{
    m_camera = new Camera(static_cast<float>(m_width), static_cast<float>(m_height));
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
    start_batch();
}

void Renderer2D::draw_quad(glm::vec2 left_bottom_corner, glm::vec2 right_top_corner, glm::vec4 r_g_b_values, glm::vec4 texture_coordinates, int texture_no)
{
    fill_vbo_data(left_bottom_corner, right_top_corner, r_g_b_values, texture_coordinates, texture_no);
}

void Renderer2D::set_sampler_array(const std::string& name_of_sampler)
{
    m_shader->setsamplerarray(name_of_sampler, static_cast<int>(MaxTextureSlots), m_texture_slot);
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
    const float tex_index = static_cast<float>(texture_no);

    m_buffer_ptr->coordinate = { left_bottom_corner.x, left_bottom_corner.y };
    m_buffer_ptr->rgba_value = r_g_b_values;
    m_buffer_ptr->texture_coordinates = { texture_coordinates.x, texture_coordinates.y };
    m_buffer_ptr->texture_index = tex_index;
    m_buffer_ptr++;

    m_buffer_ptr->coordinate = { right_top_corner.x, left_bottom_corner.y };
    m_buffer_ptr->rgba_value = r_g_b_values;
    m_buffer_ptr->texture_coordinates = { texture_coordinates.z, texture_coordinates.y };
    m_buffer_ptr->texture_index = tex_index;
    m_buffer_ptr++;

    m_buffer_ptr->coordinate = { right_top_corner.x, right_top_corner.y };
    m_buffer_ptr->rgba_value = r_g_b_values;
    m_buffer_ptr->texture_coordinates = { texture_coordinates.z, texture_coordinates.a };
    m_buffer_ptr->texture_index = tex_index;
    m_buffer_ptr++;

    m_buffer_ptr->coordinate = { left_bottom_corner.x, right_top_corner.y };
    m_buffer_ptr->rgba_value = r_g_b_values;
    m_buffer_ptr->texture_coordinates = { texture_coordinates.x, texture_coordinates.a };
    m_buffer_ptr->texture_index = tex_index;
    m_buffer_ptr++;
}

void Renderer2D::End_Scene()
{
    Flush();
}

void Renderer2D::Flush()
{
    const uint32_t size = static_cast<uint32_t>(reinterpret_cast<uint8_t*>(m_buffer_ptr) - reinterpret_cast<uint8_t*>(m_buffer_base));
    if (size == 0)
    {
        return;
    }

    const uint32_t indices = static_cast<uint32_t>((static_cast<float>(size) / static_cast<float>(sizeof(Vertex))) * 1.5f);
    m_vbo->subdata(m_buffer_base, static_cast<int>(size / sizeof(Vertex)));
    m_shader->use();
    m_vao->bind();

    for (int i = 1; i < texture_counter; i++)
    {
        m_texture[i]->bind();
    }

    GLcall(glDrawElements(GL_TRIANGLES, indices, GL_UNSIGNED_INT, nullptr));

    m_window->swapbuffer();
    glfwPollEvents();
}

Renderer2D::~Renderer2D()
{
    delete m_window;
    delete m_vao;
    delete m_vbo;
    delete[] m_buffer_base;
    delete[] m_ibo_buffer;
    delete m_ibo;
    delete m_shader;
    delete m_camera;

    for (int i = 0; i < texture_counter; i++)
    {
        delete m_texture[i];
    }
}
