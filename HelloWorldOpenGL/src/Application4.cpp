#include <GL/glew.h>

#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <numbers>
#include <Eigen/Dense>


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

/* n is # of quads, and positions and indices should get populated inside the function */
void genCurveCoords(std::vector<float>& positions, std::vector<unsigned int>& indices, unsigned int n) {

    if (n < 3)
    {
        n = 3;
    }

    // x and y must be between -1 and 1
    struct Point0 { float x = 0.8f; float y = 0.0f; };// (x coordinate, y coordinate)
    // Defining P0 matrix
    Eigen::MatrixXf p0Matrix(2, 1);
    Point0 p0;
    p0Matrix(0, 0) = p0.x;
    p0Matrix(1, 0) = p0.y;

    struct Point1 { float x = 0.4f; float y = 0.0f; };// (x coordinate, y coordinate)
    // Defining P1 Matrix
    Eigen::MatrixXf p1Matrix(2, 1);
    Point1 p1;
    p1Matrix(0, 0) = p1.x;
    p1Matrix(1, 0) = p1.y;

    struct Point2;
    struct Point3;
    float pi = std::numbers::pi_v<float>;
    float angleToRotate = (3.0 * pi) / (2.0 * (float) n);

    // Defining Angle Matrix
    Eigen::MatrixXf AngleMatrix(2, 2);
    AngleMatrix(0, 0) = cos(angleToRotate);
    AngleMatrix(0, 1) = -sin(angleToRotate);
    AngleMatrix(1, 0) = sin(angleToRotate);
    AngleMatrix(1, 1) = cos(angleToRotate);

    Eigen::MatrixXf p2Matrix(2, 1);
    Eigen::MatrixXf p3Matrix(2, 1);

    

    for (unsigned int i = 0; i < n; i++) {

        if (i == 0) {

            // Matrix Multpication between AngleMatrix and p0Matrix
            p2Matrix = AngleMatrix * p0Matrix;

            // Matrix Multpication between AngleMatrix and p1Matrix
            p3Matrix = AngleMatrix * p1Matrix;

            float testP = p2Matrix(0, 0);
            std::cout << testP << "\n" << std::endl;
            testP = p2Matrix(1, 0);
            std::cout << testP << "\n" << std::endl;
            testP = p3Matrix(0, 0);
            std::cout << testP << "\n" << std::endl;
            testP = p3Matrix(1, 0);
            std::cout << testP << "\n" << std::endl;

            positions.insert(positions.end(), { p0.x, p0.y, p1.x, p1.y, p2Matrix(0, 0), p2Matrix(1, 0), p3Matrix(0, 0), p3Matrix(1,0) });
            indices.insert(indices.end(), { 2 * i,      2 * i + 2,  2 * i + 1,
                                            2 * i + 1,  2 * i + 2,  2 * i + 3});
        }
        else {

    
            p2Matrix = AngleMatrix * p2Matrix;
            p3Matrix = AngleMatrix * p3Matrix;

            positions.insert(positions.end(), { p2Matrix(0, 0), p2Matrix(1, 0), p3Matrix(0, 0), p3Matrix(1,0) });
            indices.insert(indices.end(), { 2 * i,      2 * i + 2,  2 * i + 1,
                                            2 * i + 1,  2 * i + 2,  2 * i + 3 });

        }
     }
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

         

        //float positions[] = {
        //   -0.5f, -0.5f,    // 0
        //    0.5f,  -0.5f,   // 1
        //    0.5f, 0.5f,     // 2
        //   -0.5f,  0.5f,    // 3

        //   0.9f, 0.6f
        //};

        //unsigned int indices[] = {
        //    0, 1, 2, // The First triangle's indices path
        //    2, 3, 0, // The Second triangle's indice path
        //    0, 2, 4
        //};

        std::vector<float> positions;
        std::vector<unsigned int> indices;

        genCurveCoords(positions, indices, 100);
        
        unsigned int vao;
        GLCall(glGenVertexArrays(1, &vao));
        GLCall(glBindVertexArray(vao));

        VertexArray va; 
        // if n = 3, that makes 8 points in total with 6 triangles
        // if n = 4, that makes 10 points with 8 triangles
        // if n = 5, that makes 12 points with 10 triangles


        //       1st parameter needs direct access to data, if you make data = &positions, it doesn't point to the data.
        // Instead, you need to pass positions.data, to get to the array of positions directly.
        // 
        // 2nd parameter in vb (size) is defiend by...
        // vertices * floats in each vertex (for x and y coords, 2 floats in each vertex) * sizeOf(vertexFormat)
        GLCall(VertexBuffer vb(positions.data(), static_cast<unsigned int>(positions.size() * sizeof(float))));

        VertexBufferLayout layout;

        // 2 is the number of points per vertices
        GLCall(layout.Push<float>(2));

        GLCall(va.AddBuffer(vb, layout));
        GLCall(va.Bind());

        // (data: index data, size: how many indices)
        GLCall(IndexBuffer ib(indices.data(), static_cast<unsigned int>(indices.size())));


        GLCall(ShaderProgramSource source = ParseShader("res/shaders/Basicc.shader"));
        GLCall(unsigned int shader = CreateShader(source.VertexSource, source.FragmentSource));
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
            // count = # of indices
            GLCall(glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, nullptr));
          

            
            if (r > 1.0f)
                increment = -0.05f;
            else if (r < 0.0f)
                increment = 0.05f;

            r += increment;

            //glClearColor(1.0f, 0.0f, 1.0f, 1.0f);


            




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