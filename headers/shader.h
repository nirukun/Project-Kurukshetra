#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>

#include "error.h"

class Shader
{
private:
    unsigned int ids[2]{ 0, 0 };
    unsigned int program_id = 0;

public:
    explicit Shader(const std::string& filename);
    ~Shader();

    void use();
    void setsampler(const std::string& name, int data);
    void setsamplermatrix(const std::string& name_of_matrix, glm::mat4& matrix);
    void setsamplerarray(const std::string& name_of_matrix, int no_of_indices, int* data);
    unsigned int getid() const { return program_id; }
};
