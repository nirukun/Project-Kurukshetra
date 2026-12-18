#include "headers/error.h"
#include "headers/log.h"

void calllog()
{
    while (glGetError() != GL_NO_ERROR)
    {
    }
}

bool geterror(const char* function, const char* file, int line)
{
    while (GLenum error = glGetError())
    {
        std::ostringstream oss;
        oss << "OpenGL error code " << error << " in function '" << function << "'";
        kurukshetra::log_message(kurukshetra::LogLevel::Error, oss.str(), file, line);
        return false;
    }
    return true;
}
