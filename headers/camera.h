#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera
{
private:
    glm::vec3 camera_position = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::mat4 projection{ 1.0f };
    glm::mat4 view{ 1.0f };
    glm::mat4 view_projection{ 1.0f };

public:
    Camera(float width, float height);

    void set_projection(float width, float height);
    void viewmatrix(glm::vec3 changed_camera_pos);
    glm::vec3 get_coordinates() const { return camera_position; }
    glm::mat4 view_projection_matrix() const { return view_projection; }
};
