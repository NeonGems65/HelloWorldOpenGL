#pragma once

#include <GL/glew.h>


#define ASSERT(x) if (!(x)) __debugbreak();
#define GLCall(x) GLClearError();\
    x;\
    ASSERT(GLLogCall(#x, __FILE__, __LINE__))

void GLClearError(); // Clears all other errors before we test line of code suspected to be defective


bool GLLogCall(const char* function, const char* file, int line); // Checks first error found

