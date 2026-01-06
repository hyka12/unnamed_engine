#include <unordered_map>

#include <GLFW/glfw3.h>

#include <hk_eng/domain/opengl/input.hpp>

void (*Input_Manager::mouse_movement_callback)(double, double) = nullptr;

std::vector<Action> Input_Manager::input_actions;

std::unordered_map<std::string, int> key_refs = {
{"space", GLFW_KEY_SPACE},{"enter", GLFW_KEY_ENTER},{"tab", GLFW_KEY_TAB},
{"backspace", GLFW_KEY_BACKSPACE},{"esc", GLFW_KEY_ESCAPE},{"left", GLFW_KEY_LEFT},
{"right", GLFW_KEY_RIGHT},{"up", GLFW_KEY_UP},{"down", GLFW_KEY_DOWN},
{"l_shift", GLFW_KEY_LEFT_SHIFT},{"r_shift", GLFW_KEY_RIGHT_SHIFT},
{"l_ctrl", GLFW_KEY_LEFT_CONTROL},{"r_ctrl", GLFW_KEY_RIGHT_CONTROL},
{"l_alt", GLFW_KEY_LEFT_ALT},{"r_alt", GLFW_KEY_RIGHT_ALT},{"f1", GLFW_KEY_F1},
{"f2", GLFW_KEY_F2},{"f3", GLFW_KEY_F3},{"f4", GLFW_KEY_F4},{"f5", GLFW_KEY_F5},
{"f6", GLFW_KEY_F6},{"f7", GLFW_KEY_F7},{"f8", GLFW_KEY_F8},{"f9", GLFW_KEY_F9},
{"f10", GLFW_KEY_F10},{"f11", GLFW_KEY_F11},{"f12", GLFW_KEY_F12}};

std::unordered_map<std::string, int> mouse_refs = {{"lft_mbtn", GLFW_MOUSE_BUTTON_LEFT}, 
{"rght_mbtn", GLFW_MOUSE_BUTTON_RIGHT},{"midl_mbtn", GLFW_MOUSE_BUTTON_MIDDLE}, 
{"mbtn_4", GLFW_MOUSE_BUTTON_4}, {"mbtn_5", GLFW_MOUSE_BUTTON_5},{"mbtn_6", GLFW_MOUSE_BUTTON_6}, 
{"mbtn_7", GLFW_MOUSE_BUTTON_7}, {"mbtn_8", GLFW_MOUSE_BUTTON_8}};

void Input_Manager::handle_inputs(GLFWwindow* window) {

    for (Action& act : input_actions) {

        for (std::vector<Input>& input_seq : act.input_sequences) {

            for (Input& input : input_seq) {

                int state = GLFW_RELEASE;
                if (input.device == "Keyboard") {
                    if (input.identifier.length()>1)
                        state = glfwGetKey(window, get_keycode(input.identifier));

                    else
                        state = glfwGetKey(window, get_keycode(input.identifier[0]));

                } else if (input.device == "Mouse") {
                    state = glfwGetMouseButton(window, get_keycode(input.identifier));
                }

                input.was_pressed = input.pressed;
                input.pressed = (state == GLFW_PRESS);
            }
            
            std::string seq_behavior = input_seq[0].behavior;
            bool seq_pressed = true;
            bool seq_was_pressed = true;

            for (Input& input : input_seq) {
                if(!input.pressed)
                    seq_pressed=false;
                if(!input.was_pressed)
                    seq_was_pressed=false;
            }

            if (seq_behavior == "press" && seq_pressed && !seq_was_pressed) {
                act.callback_func();
                
            } else if (seq_behavior == "release" && !seq_pressed && seq_was_pressed) {
                act.callback_func();

            } else if (seq_behavior == "hold" && seq_pressed) {
                act.callback_func();
            }
        }
    }
}

void Input_Manager::assign_func(std::string action, void(*func)()){

    for(size_t ai = 0; ai<input_actions.size(); ai++){

        if (input_actions[ai].name == action){
            input_actions[ai].callback_func = func;
            return;
        }
    }
}

void Input_Manager::cursor_position_callback(GLFWwindow* window, double x_pos, double y_pos){
    (void)window;

    if (Input_Manager::mouse_movement_callback!=nullptr)
        Input_Manager::mouse_movement_callback(x_pos, y_pos);
}

int get_keycode(std::string str){
    std::string s = str.substr(1);

    if (key_refs.find(s) != key_refs.end()){
        return key_refs[s]; 

    } else if (mouse_refs.find(s) != mouse_refs.end()){
        return mouse_refs[s];
    } 
        
    return GLFW_KEY_UNKNOWN;
} 

int get_keycode(char c){

    switch(c){
        case 'a':
            return GLFW_KEY_A;

        case 'b': 
            return GLFW_KEY_B;

        case 'c': 
            return GLFW_KEY_C;

        case 'd': 
            return GLFW_KEY_D;

        case 'e': 
            return GLFW_KEY_E;

        case 'f':
            return GLFW_KEY_F;

        case 'g':
            return GLFW_KEY_G;

        case 'h':
            return GLFW_KEY_H;

        case 'i':
            return GLFW_KEY_I;

        case 'j':
            return GLFW_KEY_J;

        case 'k':
            return GLFW_KEY_K;

        case 'l':
            return GLFW_KEY_L;

        case 'm':
            return GLFW_KEY_M;

        case 'n':
            return GLFW_KEY_N;

        case 'o':
            return GLFW_KEY_O;

        case 'p':
            return GLFW_KEY_P;

        case 'q':
            return GLFW_KEY_Q;

        case 'r':
            return GLFW_KEY_R;

        case 's':
            return GLFW_KEY_S;

        case 't':
            return GLFW_KEY_T;

        case 'u':
            return GLFW_KEY_U;

        case 'v':
            return GLFW_KEY_V;

        case 'w':
            return GLFW_KEY_W;

        case 'x':
            return GLFW_KEY_X;

        case 'y':
            return GLFW_KEY_Y;

        case 'z':
            return GLFW_KEY_Z;

        default:
            return GLFW_KEY_UNKNOWN;
    }
};
