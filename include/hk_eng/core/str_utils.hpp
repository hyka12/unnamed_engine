#pragma once

#include <string>
#include <vector>

std::string str_tolower(std::string s);
std::string rm_spaces(std::string s);
std::vector<std::string> tokenize_str(const std::string& s, char delimiter);

