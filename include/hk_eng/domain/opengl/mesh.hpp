#pragma once

#include <string>
#include <vector>

#include <glm/glm.hpp>

#include <hk_eng/domain/opengl/buffer.hpp>
#include <hk_eng/domain/opengl/shader.hpp>

#define MAX_BONE_INFLUENCE 4

struct Vertex {

    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;

    glm::vec3 Tangent;
    glm::vec3 Bitangent;

	int m_BoneIDs[MAX_BONE_INFLUENCE];

	float m_Weights[MAX_BONE_INFLUENCE];  
};

struct Texture {
    unsigned int id;
    std::string type, path;
};

class Mesh {
public:
    std::vector<Vertex>       vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture>      textures;

    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures)
    : VBO(GL_ARRAY_BUFFER), EBO(GL_ELEMENT_ARRAY_BUFFER) {

        this->vertices = vertices;
        this->indices = indices;
        this->textures = textures;

        setup_mesh();
    }

    void draw(GL_Shader_Program &shader) 
    {
        unsigned int diffuseNr  = 1;
        unsigned int specularNr = 1;
        unsigned int normalNr   = 1;
        unsigned int heightNr   = 1;

        for(unsigned int i = 0; i < textures.size(); i++)
        {
            glActiveTexture(GL_TEXTURE0 + i);
            
            std::string number;
            std::string name = textures[i].type;

            if(name == "texture_diffuse")
                number = std::to_string(diffuseNr++);

            else if(name == "texture_specular")
                number = std::to_string(specularNr++);
                
            else if(name == "texture_normal")
                number = std::to_string(normalNr++);

            else if(name == "texture_height")
                number = std::to_string(heightNr++);

            glUniform1i(glGetUniformLocation(shader.get_id(), (name + number).c_str()), i);
            glBindTexture(GL_TEXTURE_2D, textures[i].id);
        }
        
        VAO.bind();
        glDrawElements(GL_TRIANGLES, static_cast<unsigned int>(indices.size()), GL_UNSIGNED_INT, 0);
        VAO.unbind();

        glActiveTexture(GL_TEXTURE0);
    }

private:
    GL_Vertex_Array VAO;
    GL_Buffer VBO, EBO;

    void setup_mesh()
    {
        VAO.bind();

        VBO.bind();
        VBO.set_data(vertices);

        EBO.bind();
        EBO.set_data(indices);

        VAO.add_attrib_pointer(3, GL_FLOAT, sizeof(Vertex), (void*)0);
        VAO.add_attrib_pointer(3, GL_FLOAT, sizeof(Vertex), (void*)offsetof(Vertex, Normal));
        VAO.add_attrib_pointer(2, GL_FLOAT, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));
        VAO.add_attrib_pointer(3, GL_FLOAT, sizeof(Vertex), (void*)offsetof(Vertex, Tangent));
        VAO.add_attrib_pointer(3, GL_FLOAT, sizeof(Vertex), (void*)offsetof(Vertex, Bitangent));
		VAO.add_attrib_pointer(4, GL_INT,   sizeof(Vertex), (void*)offsetof(Vertex, m_BoneIDs));
		VAO.add_attrib_pointer(4, GL_FLOAT, sizeof(Vertex), (void*)offsetof(Vertex, m_Weights));

        VAO.unbind();
    }
};
