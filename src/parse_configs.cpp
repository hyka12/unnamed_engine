#include <hk_eng/domain/opengl/input.hpp>
#include <hk_eng/data/parse_configs.hpp>

#include <hk_eng/core/str_utils.hpp>

#include <fstream>
#include <vector>
#include <string>
#include <cctype>

std::vector<Token> tokenize_config(const char* path){
    std::fstream file(path); 
    std::vector<Token> tokens; 

    if (!file.is_open()){
        return tokens;
    }

    std::string line; 
    std::string last_category; 
    while (std::getline(file, line)) { 

        if (isblank(line[0]) || line[0] == ';'){
            continue;
        }
        
        if (line[0] == '[') {

            last_category = "";
            for(char c : line){
                if (c!='[' && c!=']' && !isblank(c)){
                    last_category += c;
                }
            }

        } else if (isalpha(line[0])){
            std::vector<std::string> var = tokenize_str(line, '=');

            Token new_tok;
            new_tok.value_name = rm_spaces(var[0]);
            new_tok.value = rm_spaces(var[1]);
            new_tok.category = last_category;

            tokens.push_back(new_tok);

        }
    }

    return tokens;
}

void get_display_settings(Display_Info* display_info){

    std::vector<Token> tokens = tokenize_config("../configs/settings.ini");

    for (Token t : tokens){
        std::string setting_name = rm_spaces(t.category) + "." + rm_spaces(t.value_name);

        if (setting_name == "Graphics.Resolution"){
            std::vector<std::string> res = tokenize_str(t.value, 'x');

            display_info->width = stoi(res[0]);
            display_info->height = stoi(res[1]);
        }

        else if (setting_name == "Graphics.Anti-Aliasing"){
            display_info->anti_aliasing = is_literal_true(t.value);
        }

        else if (setting_name == "Graphics.Vsync"){
            display_info->vsync = is_literal_true(t.value);
        }

        else if (setting_name == "Graphics.Gamma"){
            display_info->gamma = is_literal_true(t.value);
        }

        else if (setting_name == "Graphics.Shadows"){
            display_info->shadows = is_literal_true(t.value);
        }
    }
}

std::vector<Action> get_input_actions() {
    std::vector<Action> input_actions;

    std::vector<Token> tokens = tokenize_config("../configs/keybinds/default.ini");
    for (Token tok : tokens){

        Action t_act;
        t_act.name = tok.value_name;

        std::vector<std::string> inputs_str = tokenize_str(tok.value, '|');
        for (std::string str : inputs_str){

            std::vector<std::string> input_info_str = tokenize_str(str, ':');
            std::vector<std::string> multiple_inputs = tokenize_str(input_info_str[0], '+');

            std::vector<Input> t_input_seq;
            for (std::string input_id : multiple_inputs){ 
                Input t_input;

                t_input.identifier = rm_spaces(input_id);
                t_input.behavior = rm_spaces(input_info_str[1]);
                t_input.device = tok.category;

                t_input_seq.push_back(t_input);
            }
            t_act.input_sequences.push_back(t_input_seq);
        }
        t_act.callback_func = nullptr;

        input_actions.push_back(t_act);
    }

    return input_actions;
}

int is_literal_true(std::string str){
    if (str_tolower(str) == "true"){
        return 1;

    } else if (str_tolower(str) == "false"){
        return 0;
    } 
    
    return -1;
}
