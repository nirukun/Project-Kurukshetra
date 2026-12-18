#include "headers/camera.h"

Camera::Camera(float width, float height)
{
    set_projection(width, height);
}

void Camera::set_projection(float width, float height)
{
    if (width <= 0.0f || height <= 0.0f)
    {
        return;
    }

    projection = glm::ortho(0.0f, width, 0.0f, height, -1.0f, 1.0f);
    view = glm::translate(glm::mat4(1.0f), -camera_position);
    view_projection = projection * view;
}

void Camera::viewmatrix(glm::vec3 changed_camera_pos)
{
    camera_position = changed_camera_pos;
    view = glm::translate(glm::mat4(1.0f), -changed_camera_pos);
    view_projection = projection * view;
}
