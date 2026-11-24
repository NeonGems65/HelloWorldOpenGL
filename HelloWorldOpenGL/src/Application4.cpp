#include <GL/glew.h>

#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <numbers>

#include "Renderer.h"

#include "VertexBuffer.h"
#include "IndexBuffer.h"

#include "VertexArray.h"

struct ShaderProgramSource
{
    std::string VertexSource;
    std::string FragmentSource;
};

static ShaderProgramSource ParseShader(const std::string& filepath) {
    std::ifstream stream(filepath);

    enum class ShaderType {
        NONE = -1, VERTEX = 0, FRAGMENT = 1
    };

    std::string line;
    std::stringstream ss[2];
    ShaderType type = ShaderType::NONE;
    while (getline(stream, line))
    {
        if (line.find("#shader") != std::string::npos)
        {

            if (line.find("vertex") != std::string::npos)
            {
                type = ShaderType::VERTEX;
            }

            else if (line.find("fragment") != std::string::npos)
            {
                type = ShaderType::FRAGMENT;
            }

        }
        else
        {
            ss[(int)type] << line << '\n';
        }

    }

    return { ss[0].str(), ss[1].str() };

}

static unsigned int CompileShader(unsigned int type, const std::string& source) {

    unsigned int id = glCreateShader(type);

    // Pointer to beginning of source string 
    const char* src = source.c_str();

    // What is the source of the shader
    glShaderSource(id, 1, &src, nullptr);

    // Compile
    glCompileShader(id);

    // TODO: Error Handling
    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);
    if (result == GL_FALSE) {

        int length;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        char* message = (char*)alloca(length * sizeof(char));
        glGetShaderInfoLog(id, length, &length, message);
        std::cout << "Failed to compile" << (type == GL_VERTEX_SHADER ? "vertex" : "fragment") << "shader!" << std::endl;
        std::cout << message << std::endl;
        glDeleteShader(id);
        return 0;


        ;
    }

    return id;



}

static unsigned int CreateShader(const std::string& vertexShader, const std::string& fragmentShader) {

    unsigned int program = glCreateProgram();
    unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexShader);
    unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentShader);

    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glValidateProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    return program;



}


int main(void)
{
    GLFWwindow* window;

    /* Initialize the library */
    if (!glfwInit())
        return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);



    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    glfwSwapInterval(1);

    if (glewInit() != GLEW_OK)
        std::cout << "Error!" << std::endl;

    std::cout << glGetString(GL_VERSION) << std::endl;
    {

         

        float positions[] = {
           -0.5f, -0.5f,    // 0
            0.5f,  -0.5f,   // 1
            0.5f, 0.5f,     // 2
           -0.5f,  0.5f,    // 3
        };

        unsigned int indices[] = {
            0, 1, 2, // The First triangle's indices path
            2, 3, 0 // The Second triangle's indice path
        };

        //std::vector<float> positions;
        //std::vector<unsigned int> indices;

        ///* n is # of quads, and positions and indices should get populated inside the function */
        //void genCurveCoords(std::vector<float>&positions, std::vector<unsigned int>&indices, unsigned int n) {
        //    
        //    if (n < 3)
        //        { n = 3; }
        //    struct p0 { float x = 3.0f; float y = 0.0f; }// (x coordinate, y coordinate)
        //    struct p1 { float x = 1.5f; float y = 0.0f; }// (x coordinate, y coordinate)
        //    //p2;
        //    //p3;
        //    float pi = std::numbers::pi<float>;
        //    float angleToRotate = (3 * pi ) / 2n);
        //    for (int i = 0; i < n; i++) {

        //        if (i = 0) {
        //            p2 = matrixMultipication([p0.x, p0.y] * [cos(angleToRotate) | -sin(angleToRotate),
        //                sin(angleToRotate) | cos(angleToRotate)]

        //                p3 = matrixMultipication([p1.x, p1.y] * [cos(angleToRotate) | -sin(angleToRotate),
        //                    sin(angleToRotate) | cos(angleToRotate)]

        //                    positions.add(p0, p1, p2, p3)
        //                    indices.add(2i, 2i + 2, 2i + 1, // triangle 1
        //                        2i + 1, 2i + 2, 2i + 3); // triangle 2
        //        }

        //        else {


        //            p2 = matrixMultipication([p2.x, p2.y] * [cos(angleToRotate) | -sin(angleToRotate),
        //                sin(angleToRotate) | cos(angleToRotate)]

        //                p3 = matrixMultipication([p3.x, p3.y] * [cos(angleToRotate) | -sin(angleToRotate),
        //                    sin(angleToRotate) | cos(angleToRotate)]

        //                    positions.add(p2, p3)
        //                    indices.add(2i, 2i + 2, 2i + 1, // triangle 3
        //                        2i + 1, 2i + 2, 2i + 3); // triangle 4



        //        }

        //    }
        //};




        unsigned int vao;
        GLCall(glGenVertexArrays(1, &vao));
        GLCall(glBindVertexArray(vao));

        VertexArray va;
        GLCall(VertexBuffer vb(positions, 4 * 2 * sizeof(float)));

        VertexBufferLayout layout;

        GLCall(layout.Push<float>(2));

        GLCall(va.AddBuffer(vb, layout));
        GLCall(va.Bind());

        

        GLCall(IndexBuffer ib(indices, 6));


        ShaderProgramSource source = ParseShader("res/shaders/Basicc.shader");
        unsigned int shader = CreateShader(source.VertexSource, source.FragmentSource);
        GLCall(glUseProgram(shader));


        GLCall(int location = glGetUniformLocation(shader, "u_Color"));
        GLCall(ASSERT(location != -1));
        GLCall(glUniform4f(location, 0.8f, 0.3f, 0.8f, 1.0f));

        GLCall(glBindVertexArray(0));
        GLCall(glUseProgram(0));
        GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
        GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));


        float r = 0.0f;
        float increment = 0.05f;

        /* Loop until the user closes the window */
        while (!glfwWindowShouldClose(window))
        {
            /* Render here */
            GLCall(glClear(GL_COLOR_BUFFER_BIT));

            GLCall(glUseProgram(shader));
            GLCall(glUniform4f(location, r, 0.3f, 0.8f, 1.0f));

            /*Now to define the vertex attribute for the triangle*/

            GLCall(va.Bind());
            GLCall(ib.Bind());

            // Will draw the buffer that is currently binded to memory (similar to state machine)
            GLCall(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr));
          

            
            if (r > 1.0f)
                increment = -0.05f;
            else if (r < 0.0f)
                increment = 0.05f;

            r += increment;

            glEnd();

            




            /* Swap front and back buffers */
            GLCall(glfwSwapBuffers(window));


            /* Poll for and process events */
            GLCall(glfwPollEvents());
        }

        GLCall(glDeleteProgram(shader));
    }

    glfwTerminate();
    return 0;
}