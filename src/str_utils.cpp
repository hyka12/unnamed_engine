#include <cctype>
#include <string>
#include <vector>

std::vector<std::string> tokenize_str(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string currentToken;
    size_t start = 0;
    size_t end = s.find(delimiter);

    while (end != std::string::npos) {
        tokens.push_back(s.substr(start, end - start));
        start = end + 1;
        end = s.find(delimiter, start);
    }

    tokens.push_back(s.substr(start)); 
    
    return tokens;
}

std::string rm_spaces(std::string s){
    std::string new_str;

    for (char c : s){
        if (!isspace(c)){
            new_str+=c;
        }
    }

    return new_str;
}

std::string str_tolower(std::string s){
    std::string new_str;

    for(char c: s){
        new_str += std::tolower(c);
    }

    return new_str;
}
