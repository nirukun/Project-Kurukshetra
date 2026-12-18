#include "headers/vao.h"

#include <cstddef>

Vao::Vao()
{
    GLcall(glGenVertexArrays(1, &id));
    GLcall(glBindVertexArray(id));
}

Vao::Vao(int slot_no, int no_of_vertices, int stride, int first_elements_place, bool normalized)
{
    if (id == 0)
    {
        glGenVertexArrays(1, &id);
    }
    GLcall(glBindVertexArray(id));
    GLcall(glVertexAttribPointer(
        slot_no,
        no_of_vertices,
        GL_FLOAT,
        normalized ? GL_TRUE : GL_FALSE,
        stride,
        reinterpret_cast<void*>(static_cast<std::size_t>(first_elements_place))));
    GLcall(glEnableVertexAttribArray(slot_no));
}

void Vao::bind()
{
    if (id == 0)
    {
        glGenVertexArrays(1, &id);
    }
    GLcall(glBindVertexArray(id));
}

void Vao::unbind()
{
    GLcall(glBindVertexArray(0));
}

void Vao::loaddata(int slot_no, int no_of_vertices, int stride, int first_elements_place, bool normalized)
{
    bind();
    GLcall(glVertexAttribPointer(
        slot_no,
        no_of_vertices,
        GL_FLOAT,
        normalized ? GL_TRUE : GL_FALSE,
        static_cast<GLsizei>(sizeof(float)) * stride,
        reinterpret_cast<void*>(static_cast<std::size_t>(first_elements_place) * sizeof(float))));
    GLcall(glEnableVertexAttribArray(slot_no));
}

Vao::~Vao()
{
    GLcall(glDeleteVertexArrays(1, &id));
}
