#pragma once

#include <glad/glad.h>

#include "error.h"

class Ibo
{
private:
    unsigned int ibo_id = 0;

public:
    Ibo() = default;
    Ibo(unsigned int* array, int size);
    void loaddata(unsigned int* array, int size);
    void bind();
    void unbind();
    ~Ibo();
};
