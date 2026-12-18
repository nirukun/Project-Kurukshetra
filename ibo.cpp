#include "headers/ibo.h"

Ibo::Ibo(unsigned int* array, int size)
{
    GLcall(glGenBuffers(1, &ibo_id));
    GLcall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo_id));
    GLcall(glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, array, GL_DYNAMIC_DRAW));
}

void Ibo::bind()
{
    if (ibo_id == 0)
    {
        GLcall(glGenBuffers(1, &ibo_id));
    }
    GLcall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo_id));
}

void Ibo::unbind()
{
    GLcall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
}

void Ibo::loaddata(unsigned int* array, int size)
{
    bind();
    GLcall(glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, array, GL_DYNAMIC_DRAW));
}

Ibo::~Ibo()
{
    GLcall(glDeleteBuffers(1, &ibo_id));
}
