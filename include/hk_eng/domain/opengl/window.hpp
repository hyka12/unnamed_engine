#pragma once

#include <hk_eng/data/parse_configs.hpp>

void init_settings(Display_Info display_info);

class Window{
private:
    GLFWwindow* glfw_window;

    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);

public:
    Window(int width, int height, const char* title);
    ~Window();

    GLFWwindow* get_window(){return glfw_window;}
};
