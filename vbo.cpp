#include "headers/vbo.h"
#include "headers/log.h"

Vbo::Vbo(int size)
{
    glGenBuffers(1, &id);
    GLcall(glBindBuffer(GL_ARRAY_BUFFER, id));
    GLcall(glBufferData(GL_ARRAY_BUFFER, size, nullptr, GL_DYNAMIC_DRAW));
}

void Vbo::bind()
{
    if (id == 0)
    {
        LOG_WARN("Vbo::bind called before buffer allocation; generating buffer");
        GLcall(glGenBuffers(1, &id));
    }
    GLcall(glBindBuffer(GL_ARRAY_BUFFER, id));
}

void Vbo::unbind()
{
    GLcall(glBindBuffer(GL_ARRAY_BUFFER, 0));
}

float* Vbo::get_data_from_vram(float* array, int size)
{
    bind();
    glBindBuffer(GL_ARRAY_BUFFER, id);
    glGetBufferSubData(GL_ARRAY_BUFFER, 0, size, array);
    return array;
}

Vbo::~Vbo()
{
    GLcall(glDeleteBuffers(1, &id));
}
