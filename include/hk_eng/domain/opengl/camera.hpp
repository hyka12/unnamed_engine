#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
    public:
        Camera(float fov_rad, float near, float far) : m_fov_rad(fov_rad), m_near(near), m_far(far) {
            m_front = glm::normalize(glm::vec3(0.0f) - m_pos);
            update_basis_vectors();
        }

        void move_to(glm::vec3 pos) {m_pos = pos;}
        void move(glm::vec3 pos) {m_pos += pos;}

        void rotate(float yaw_rad, float pitch_rad){
            yaw_rad = glm::radians(-90.0f) + yaw_rad;

            m_front.x = cos(yaw_rad) * cos(pitch_rad);
            m_front.y = sin(pitch_rad);
            m_front.z = sin(yaw_rad) * cos(pitch_rad);

            m_front = glm::normalize(m_front);

            update_basis_vectors();
        }

        glm::vec3 get_pos() { return m_pos; }
        glm::vec3 get_front() { return m_front; }
        glm::vec3 get_up() { return m_up; } 

        void get_basis (glm::vec3& pos, glm::vec3& front, glm::vec3& up){
            pos = m_pos;
            front = m_front;
            up = m_up;
        }

        glm::mat4 get_proj() {
            float aspect_ratio = (float) 1920 / 1080;
            return glm::perspective(m_fov_rad, aspect_ratio, m_near, m_far);
        }

        glm::mat4 get_view() { return glm::lookAt(m_pos, m_pos + m_front, m_up); }

    private:
        float m_fov_rad, m_near, m_far;
        glm::vec3 m_pos = glm::vec3(0.0f, 0.0f, 3.0f), m_front, m_up, m_right;

        void update_basis_vectors() {
            m_right = glm::normalize(glm::cross(m_front, glm::vec3(0.0f, 1.0f, 0.0f)));
            m_up = glm::normalize(glm::cross(m_right, m_front)); 
        }
};
