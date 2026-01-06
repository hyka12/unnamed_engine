#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>

#include <string>
#include <iostream>

class GL_Shader
{
  public:
    GL_Shader(std::string path, GLenum shader_type);
    ~GL_Shader();

  private:
    GLuint m_id;

    friend class GL_Shader_Program;

    std::string read_file(std::string path);
    void compile_shader();
};

class GL_Shader_Program 
{
  public:
    GL_Shader_Program() { m_id = glCreateProgram(); }
    //~GL_Shader_Program() { glDeleteProgram(m_id); }

    void use(){ glUseProgram(m_id); }
    void add_shader(GL_Shader shader) { glAttachShader(m_id, shader.m_id); }

    void link_shader() { 
        glLinkProgram(m_id); 

        int success;
        char infoLog[512];
        glGetProgramiv(m_id, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(m_id, 512, NULL, infoLog);
            std::cerr << "Err during linking \n" << infoLog << std::endl;
        } 
    }

    GLuint get_id(){ return m_id; }

    void set_bool(const std::string &name, bool value) const   { glUniform1i(glGetUniformLocation(m_id, name.c_str()), (int)value); }
    void set_int(const std::string &name, int value) const     { glUniform1i(glGetUniformLocation(m_id, name.c_str()), value); }
    void set_float(const std::string &name, float value) const { glUniform1f(glGetUniformLocation(m_id, name.c_str()), value); }

    void set_vec2(const std::string &name, const glm::vec2 &value) const { glUniform2fv(glGetUniformLocation(m_id, name.c_str()), 1, &value[0]); }
    void set_vec2(const std::string &name, float x, float y) const       { glUniform2f(glGetUniformLocation(m_id, name.c_str()), x, y); }

    void set_vec3(const std::string &name, const glm::vec3 &value) const    { glUniform3fv(glGetUniformLocation(m_id, name.c_str()), 1, &value[0]); }
    void set_vec3(const std::string &name, float x, float y, float z) const { glUniform3f(glGetUniformLocation(m_id, name.c_str()), x, y, z); }

    void set_vec4(const std::string &name, const glm::vec4 &value) const             { glUniform4fv(glGetUniformLocation(m_id, name.c_str()), 1, &value[0]); }
    void set_vec4(const std::string &name, float x, float y, float z, float w) const { glUniform4f(glGetUniformLocation(m_id, name.c_str()), x, y, z, w); }

    void set_mat2(const std::string &name, const glm::mat2 &mat) const { glUniformMatrix2fv(glGetUniformLocation(m_id, name.c_str()), 1, GL_FALSE, &mat[0][0]); }
    void set_mat3(const std::string &name, const glm::mat3 &mat) const { glUniformMatrix3fv(glGetUniformLocation(m_id, name.c_str()), 1, GL_FALSE, &mat[0][0]); }
    void set_mat4(const std::string &name, const glm::mat4 &mat) const { glUniformMatrix4fv(glGetUniformLocation(m_id, name.c_str()), 1, GL_FALSE, &mat[0][0]); }

  private:
    GLuint m_id;
};
