#include <iostream>
#include <fstream>
#include <cstring>

#include <hk_eng/domain/opengl/shader.hpp>

GL_Shader::GL_Shader(std::string path, GLenum shader_type) {

    std::string src = read_file(path);
    const char* shader_src = src.c_str();

    m_id = glCreateShader(shader_type);
    glShaderSource(m_id, 1, &shader_src, nullptr);
    glCompileShader(m_id);

    int success;
    char infoLog[512];
    glGetShaderiv(m_id, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(m_id, 512, NULL, infoLog);
        throw std::runtime_error(std::string("Err in file '") + path + std::string("'")); 
    }
}

GL_Shader::~GL_Shader(){
    glDeleteShader(m_id);
}

std::string GL_Shader::read_file(std::string path){

    std::ifstream file(path, std::ios::binary);
    if (!file) throw std::runtime_error(std::string("Err opening file '") + path + std::string("'"));

    return { std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>() };
}

