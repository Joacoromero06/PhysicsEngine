#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

int main(void)
{
    // START: init of the state machine framework
    glfwInit();

    // VERSION: this app works for glfw3.x
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);

    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // WINDOW: create window object and verification
    GLFWwindow* window = glfwCreateWindow(800, 600, "Hello glfw", NULL, NULL);
    if(! window )
    {
        std::cout << "Failed to create window" <<std::endl;
        glfwTerminate();
        return -1;
    }
    // WINDOW CONTEXT: prepare context of framework for window
    glfwMakeContextCurrent(window);

    // GLAD INITIALIZATION: 
    if( !gladLoadGLLoader((GLADloadproc) glfwGetProcAddress) ) 
    {
        std::cout << "Failed to initializate GLAD" << std::endl;
        return -1;
    }

    // SIZE OF RENDER: (x,y) of left corner window. x:(-1,1)->(0,800) - y:(-1,1)->(0,600)
    glViewport(0,0,800,600);

    // SETTING CALLBACKS FUNCTIONS: resize function to change window size
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    while (!glfwWindowShouldClose(window))
    {
        // INPUT
        processInput(window);

        /* RENDER */
        glClearColor(0.3, 0.5, 0.4, 0.2);  // State setting 
        glClear(GL_COLOR_BUFFER_BIT); // State using, also clear buffer specified

        // SWAP
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();

}

void framebuffer_size_callback(GLFWwindow* w, int widht, int height){
    glViewport(0,0,widht, height);
}
void processInput(GLFWwindow* window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if(glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS){
        glClearColor(1,0,0,0);
        glClear(GL_COLOR_BUFFER_BIT);    
    }
        
}
