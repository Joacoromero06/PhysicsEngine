#include <glad/glad.h>  // Include GLAD before GLFW
#include <GLFW/glfw3.h>
#include <iostream>

// Function prototypes
void checkCompilation(unsigned int shader);
void checkLinking(unsigned int program);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);

int main() {
    // ------------------------------------
    // 1. INITIALIZATION 
    // ------------------------------------
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create Window
    GLFWwindow* window = glfwCreateWindow(800, 600, "My C++ Engine", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Load OpenGL (GLAD) - CRITICAL: Must happen before any gl functions!
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // ------------------------------------
    // 2. SHADERS (The "Instructions")
    // ------------------------------------ 
    const char *VSsource = "#version 330 core\n"
                           "layout (location = 0) in vec3 aPos;\n"
                           "void main()\n"
                           "{\n"
                           "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
                           "}\0";

    const char *FSsource = "#version 330 core\n"
                           "out vec4 FragColor;\n"
                           "void main()\n"
                           "{\n"
                           "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n" // Orange
                           "}\n\0";

    // Compile Vertex Shader
    unsigned int VS = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(VS, 1, &VSsource, NULL);
    glCompileShader(VS);
    checkCompilation(VS);

    // Compile Fragment Shader
    unsigned int FS = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(FS, 1, &FSsource, NULL);
    glCompileShader(FS);
    checkCompilation(FS);

    // Link Program
    unsigned int SP = glCreateProgram();
    glAttachShader(SP, VS);
    glAttachShader(SP, FS);
    glLinkProgram(SP);
    checkLinking(SP);

    // Clean up shaders (they are inside the program now)
    glDeleteShader(VS);
    glDeleteShader(FS);

    // ------------------------------------
    // 3. BUFFERS & OBJECTS (The "Data")
    // ------------------------------------
    float vertices[] = {
        -0.5f, -0.5f, 0.0f, // Left
         0.5f, -0.5f, 0.0f, // Right
         0.0f,  0.5f, 0.0f  // Top
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // CRITICAL ORDER:
    // 1. Bind VAO (Start Recording)
    glBindVertexArray(VAO);

    // 2. Bind VBO (Put tape in deck)
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // 3. Set Attributes (Tell OpenGL how to read the tape)
    // 0 = location, 3 = floats per vertex, GL_FLOAT, false, stride, offset
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // 4. Unbind (Stop Recording)
    // Unbind VBO is allowed (the VAO remembers the pointer, not the binding)
    glBindBuffer(GL_ARRAY_BUFFER, 0); 
    // Unbind VAO so we don't accidentally mess it up later
    glBindVertexArray(0); 

    // ------------------------------------
    // 4. RENDER LOOP (The "Pulse")
    // ------------------------------------
    while (!glfwWindowShouldClose(window)) {
        // Input
        processInput(window);

        // Render
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw the Triangle
        glUseProgram(SP);        // 1. Activate Shader
        glBindVertexArray(VAO);  // 2. Bind the "Recorded State"
        glDrawArrays(GL_LINE_STRIP, 0, 3); // 3. Draw
        // glBindVertexArray(0); // (Optional) Unbind

        // Swap buffers
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(SP);

    glfwTerminate();
    return 0;
}

// ------------------------------------
// HELPER FUNCTIONS
// ------------------------------------
void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void checkCompilation(unsigned int shader) {
    int success;
    char logs[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, logs);
        std::cout << "ERROR::SHADER::COMPILATION_FAILED\n" << logs << std::endl;
    }
}

void checkLinking(unsigned int program) {
    int success;
    char logs[512];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, NULL, logs);
        std::cout << "ERROR::PROGRAM::LINKING_FAILED\n" << logs << std::endl;
    }
}