#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

#include <hk_eng/data/parse_configs.hpp>
#include <hk_eng/domain/opengl/glad.hpp>
#include <hk_eng/domain/opengl/window.hpp>
#include <hk_eng/domain/opengl/shader.hpp>
#include <hk_eng/domain/opengl/buffer.hpp>
#include <hk_eng/domain/opengl/camera.hpp>
#include <hk_eng/domain/opengl/model.hpp>
#include <hk_eng/domain/opengl/input.hpp>

#include <hk/logger/log.hpp>

#define SCR_WIDTH 1920
#define SCR_HEIGHT 1080

struct Settings{
    std::vector<Action> input_actions;
    Display_Info display_info;
};

Settings read_all_configs(){
    Settings settings;

    get_display_settings(&settings.display_info);
    settings.input_actions = get_input_actions();

    return settings;
}

float deltaTime = 0.0f, lastFrame = 0.0f;
Settings settings;
GLFWwindow* glfw_window;

Camera camera(glm::radians(90.0f), 0.1f, 100.0f);
bool cam_fst = false;

void forward(){camera.move_to(camera.get_pos() += camera.get_front()*((cam_fst) ? 0.25f:0.05f));}
void backward(){camera.move_to(camera.get_pos() -= camera.get_front()*((cam_fst) ? 0.25f:0.05f));}
void left(){camera.move_to(camera.get_pos() -= glm::normalize(glm::cross(camera.get_front(), camera.get_up()))*((cam_fst) ? 0.25f:0.05f));}
void right(){camera.move_to(camera.get_pos() += glm::normalize(glm::cross(camera.get_front(), camera.get_up()))*((cam_fst) ? 0.25f:0.05f));}
void fast(){cam_fst=true;}
void fast_rel(){cam_fst=false;}

void escape(){glfwSetWindowShouldClose(glfw_window, 1);}

void look(double x, double y){
    static float cam_x, cam_y;
    static glm::vec2 mouse_pos, mouse_delta;

    mouse_delta = glm::vec2(x,y) - mouse_pos;
    mouse_pos = glm::vec2(x,y);

    camera.rotate(cam_x+=mouse_delta.x*0.0025f, cam_y-=mouse_delta.y*0.0025f);
}

int main(int argc, char** argv) {
    (void)argc; (void)argv;

    Hk_Log_Opts opts;
    opts.enable_cout = true;
    Hk_Log log("general", opts);

    settings = read_all_configs();

    Window window(SCR_WIDTH, SCR_HEIGHT, "window");
    glfw_window = window.get_window();

    init_glad();
    init_viewport(glfw_window);
    init_settings(settings.display_info);

    glfwSetInputMode(glfw_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    Input_Manager &input_mgr = Input_Manager::getInstance();
    input_mgr.add_keybind_info(settings.input_actions);
    input_mgr.set_glfw_callbacks(glfw_window);

    input_mgr.assign_func("Move_Forward", forward);
    input_mgr.assign_func("Move_Backward", backward);
    input_mgr.assign_func("Move_Left", left);
    input_mgr.assign_func("Move_Right", right);

    input_mgr.assign_func("Move_Fast", fast);
    input_mgr.assign_func("Move_Fast(release)", fast_rel);

    input_mgr.assign_func("Escape", escape);

    input_mgr.assign_mouse_movement_callback(look);
    input_mgr.debug_print();

    stbi_set_flip_vertically_on_load(true);
    glEnable(GL_DEPTH_TEST);

    GL_Shader_Program basic_shader;
    basic_shader.add_shader(GL_Shader("../resources/shaders/model_loading.vs", GL_VERTEX_SHADER)); 
    basic_shader.add_shader(GL_Shader("../resources/shaders/model_loading.fs", GL_FRAGMENT_SHADER)); 
    basic_shader.link_shader();

    Log_Stopwatch(log, "loading model");
    Model backpack("../resources/objects/backpack/backpack.obj");
    Log_Stopwatch(log, "loading model"); 

    while (!glfwWindowShouldClose(glfw_window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        input_mgr.handle_inputs(glfw_window);

        glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        basic_shader.use();
        basic_shader.set_mat4("projection", camera.get_proj());
        basic_shader.set_mat4("view", camera.get_view());
        basic_shader.set_mat4("model", glm::mat4(1.0f));
        
        backpack.draw(basic_shader);

        glfwSwapBuffers(glfw_window);
        glfwPollEvents();
    }

    return 0;
}
