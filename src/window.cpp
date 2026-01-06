#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include  <hk_eng/domain/opengl/window.hpp>

Window::Window(int width, int height, const char* title) {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

    glfw_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (glfw_window == nullptr) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
    }

    glfwMakeContextCurrent(glfw_window); 
    glfwSetFramebufferSizeCallback(glfw_window, framebuffer_size_callback);
}

Window::~Window(){
   glfwDestroyWindow(glfw_window);
   glfwTerminate(); 
}

void Window::framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    (void)window; glViewport(0, 0, width, height);
}

void init_settings(Display_Info display_info){
    if (display_info.vsync){
        //...
    }

    if (display_info.anti_aliasing){
        glEnable(GL_MULTISAMPLE);  
    }

    if (display_info.backface_culling){
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CCW);
    }else{
        glDisable(GL_CULL_FACE);
    }

    if (display_info.gamma){
        glEnable(GL_FRAMEBUFFER_SRGB); 
    }
}
