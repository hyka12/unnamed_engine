#pragma once

#include <glad/glad.h>
#include <vector>

class GL_Vertex_Array {
public:
    GL_Vertex_Array() { glGenVertexArrays(1, &m_id);}

    void add_attrib_pointer(GLint size, GLenum type, GLsizei stride, const void * pointer) {
        glEnableVertexAttribArray(m_attrib_count);
        glVertexAttribPointer(m_attrib_count++, size, type, GL_FALSE, stride, pointer);
    }

    void add_attrib_ipointer(GLint size, GLenum type, GLsizei stride, const void * pointer) {
        glEnableVertexAttribArray(m_attrib_count);
        glVertexAttribIPointer(m_attrib_count++, size, type, stride, pointer);
        
    }

    void bind() { glBindVertexArray(m_id); }
    void unbind() { glBindVertexArray(0); }

    void free() { glDeleteVertexArrays(1, &m_id); }

private:
    unsigned int m_id;
    unsigned int m_attrib_count = 0;
};

class GL_Buffer {
public:
    GL_Buffer(GLenum buffer_type) : m_gl_buf_type(buffer_type) { glGenBuffers(1, &m_id); }

    template<typename T>
    void set_data(const std::vector<T>& data) {
        glBufferData(m_gl_buf_type, data.size() * sizeof(T), data.data(), GL_STATIC_DRAW);
    }

    void bind() { glBindBuffer(m_gl_buf_type, m_id); }
    void unbind() { glBindBuffer(m_gl_buf_type, 0); }

    void free() { glDeleteBuffers(1, &m_id); }

private:
    unsigned int m_id;
    unsigned int m_gl_buf_type;
};
