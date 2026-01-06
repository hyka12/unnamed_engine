#pragma once 

#include <string>
#include <iostream>

#include <hk_eng/core/str_utils.hpp>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

int get_keycode(std::string str);
int get_keycode(char c);

struct Input{
    std::string identifier, behavior, device;
    bool pressed = false, was_pressed = false;
};

struct Action{
    std::string name;
    std::vector<std::vector<Input>> input_sequences;
    void(*callback_func)();
};

class Input_Manager{
private:
    static std::vector<Action> input_actions;

    static void cursor_position_callback(GLFWwindow* window, double x_pos, double y_pos);
    static void(*mouse_movement_callback)(double, double);

    Input_Manager() = default;

    Input_Manager(const Input_Manager&) = delete;
    Input_Manager& operator=(const Input_Manager&) = delete;

public:
    static Input_Manager& getInstance(){
        static Input_Manager instance;
        return instance;
    }

    void add_keybind_info(std::vector<Action> new_input_actions){input_actions = new_input_actions;}

    void set_glfw_callbacks(GLFWwindow* window){glfwSetCursorPosCallback(window, cursor_position_callback);}

    void debug_print(){

        for (Action action : input_actions){
            std::cout << "\naction: " << action.name;

            if (action.callback_func!=nullptr){
                std::cout << ", func:binded";
            }else{
                std::cout << ", func:not binded";
            }
            
            std::cout << "\n    input sequences:";

            for(std::vector<Input> input_seq : action.input_sequences){
                std::cout << "\n        ";
                for(Input input : input_seq){
                    std::cout << input.identifier << ", behavior:" << input.behavior << ", device:" << input.device << " ";
                }
            }
            std::cout << "\n";
            
        }
    }

    void assign_func(std::string action, void(*func)());

    void assign_mouse_movement_callback(void(*mouse_callback)(double, double)){mouse_movement_callback = mouse_callback;} 

    void handle_inputs(GLFWwindow* window);
    
};
