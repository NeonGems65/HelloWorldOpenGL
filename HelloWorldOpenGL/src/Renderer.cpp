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

void Renderer::Draw(const VertexArray& va, const IndexBuffer& ib, const Shader& shader) const

{
    shader.Bind();
    /*Now to define the vertex attribute for the triangle*/
    GLCall(va.Bind());
    GLCall(ib.Bind());

    // Will draw the buffer that is currently binded to memory (similar to state machine)
    // count = # of indices
    GLCall(glDrawElements(GL_TRIANGLES, ib.GetCount(), GL_UNSIGNED_INT, nullptr));

}

void Renderer::Clear() const
{
    GLCall(glClear(GL_COLOR_BUFFER_BIT));

}