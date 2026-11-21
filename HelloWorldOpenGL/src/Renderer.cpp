#include "Renderer.h"
#include <iostream>

void GLClearError() // Clears all other errors before we test line of code suspected to be defective
{
    while (glGetError() != GL_NO_ERROR);
}

bool GLLogCall(const char* function, const char* file, int line) // Checks first error found
{
    while (GLenum error = glGetError())
    {
        std::cout << "[OpenGL Error] (" << error << "): "
            << function << " " << file << ": " << line <<
            std::endl;
        return false;
    };
    return true;
}

