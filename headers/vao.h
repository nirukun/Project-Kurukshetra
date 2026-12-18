#pragma once

#include <glad/glad.h>

#include "error.h"

class Vao
{
private:
    unsigned int id = 0;

public:
    Vao();
    Vao(int slot_no, int no_of_vertices, int stride, int first_elements_place, bool normalized);
    void bind();
    void unbind();
    void loaddata(int slot_no, int no_of_vertices, int stride, int first_elements_place, bool normalized);
    ~Vao();
};
