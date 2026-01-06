#include <hk_eng/domain/opengl/glad.hpp>
#include <glad/glad.h>

void init_glad(){
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to iniialize GLAD\n";
        //Log_Error(log, "Failed to initialize GLAD");
    }
}

void init_viewport(GLFWwindow* window){

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);

    glViewport(0, 0, width, height);
}
