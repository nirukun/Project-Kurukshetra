#include "headers/shader.h"
#include "headers/log.h"

#include <fstream>
#include <sstream>

Shader::Shader(const std::string& filename)
{
    enum class ShaderType
    {
        None = -1,
        Vertex = 0,
        Fragment = 1
    };

    std::ifstream readdata(filename, std::ios::binary);
    if (!readdata.is_open())
    {
        LOG_ERROR("Failed to open shader file: " << filename);
        MY_ASSERT(false);
        return;
    }

    std::string readingline;
    std::stringstream strings[2];
    ShaderType current_type = ShaderType::None;

    while (std::getline(readdata, readingline))
    {
        if (readingline.find("#shader") != std::string::npos)
        {
            if (readingline.find("vertex") != std::string::npos)
            {
                current_type = ShaderType::Vertex;
            }
            else if (readingline.find("fragment") != std::string::npos)
            {
                current_type = ShaderType::Fragment;
            }
        }
        else if (current_type != ShaderType::None)
        {
            strings[static_cast<int>(current_type)] << readingline << '\n';
        }
    }

    const std::string svertex = strings[0].str();
    const char* vertex_src = svertex.c_str();
    const std::string sfragment = strings[1].str();
    const char* fragment_src = sfragment.c_str();

    ids[0] = glCreateShader(GL_VERTEX_SHADER);
    ids[1] = glCreateShader(GL_FRAGMENT_SHADER);
    program_id = glCreateProgram();

    GLcall(glShaderSource(ids[0], 1, &vertex_src, nullptr));
    GLcall(glShaderSource(ids[1], 1, &fragment_src, nullptr));

    int success = 0;
    constexpr int InfoLogSize = 512;
    char infoLog[InfoLogSize];

    GLcall(glCompileShader(ids[0]));
    glGetShaderiv(ids[0], GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(ids[0], InfoLogSize, nullptr, infoLog);
        LOG_ERROR("Vertex shader compilation failed (" << filename << "):\n" << infoLog);
        MY_ASSERT(false);
    }

    GLcall(glCompileShader(ids[1]));
    glGetShaderiv(ids[1], GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(ids[1], InfoLogSize, nullptr, infoLog);
        LOG_ERROR("Fragment shader compilation failed (" << filename << "):\n" << infoLog);
        MY_ASSERT(false);
    }

    GLcall(glAttachShader(program_id, ids[0]));
    GLcall(glAttachShader(program_id, ids[1]));
    GLcall(glLinkProgram(program_id));

    glGetProgramiv(program_id, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(program_id, InfoLogSize, nullptr, infoLog);
        LOG_ERROR("Shader program link failed (" << filename << "):\n" << infoLog);
        MY_ASSERT(false);
    }

    GLcall(glDeleteShader(ids[0]));
    GLcall(glDeleteShader(ids[1]));
}

void Shader::use()
{
    GLcall(glUseProgram(program_id));
}

void Shader::setsampler(const std::string& name, int data)
{
    const int address = glGetUniformLocation(program_id, name.c_str());
    GLcall(glUniform1i(address, data));
}

void Shader::setsamplermatrix(const std::string& name_of_matrix, glm::mat4& matrix)
{
    use();
    const int address = glGetUniformLocation(program_id, name_of_matrix.c_str());
    GLcall(glUniformMatrix4fv(address, 1, GL_FALSE, &matrix[0][0]));
}

void Shader::setsamplerarray(const std::string& name_of_matrix, int no_of_indices, int* data)
{
    use();
    const int address = glGetUniformLocation(program_id, name_of_matrix.c_str());
    GLcall(glUniform1iv(address, no_of_indices, data));
}

Shader::~Shader()
{
    GLcall(glDeleteProgram(program_id));
}
