#pragma once

#include <hk_eng/domain/opengl/input.hpp>
#include <string>
#include <vector>

struct Token {
    std::string category;
    std::string value_name;
    std::string value;
};

std::vector<Token> tokenize(const char* path);

struct Display_Info{
    int width, height;
    int vsync, gamma, shadows;
    int anti_aliasing, backface_culling;
};

int is_literal_true(std::string);

void get_display_settings(Display_Info* display_info);
std::vector<Action> get_input_actions();

