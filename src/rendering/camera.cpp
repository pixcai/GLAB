#include "camera.h"

namespace glab::rendering {

Camera::Camera() {
    position = glm::vec3{0.0f, 4.0f, 8.0f};
    distance = glm::length(position);
    rotation = glm::quatLookAt(glm::normalize(-position), glm::vec3{0.0f, 1.0f, 0.0f});
    UpdateViewMatrix();
    UpdateProjectionMatrix();
}

void Camera::UpdateViewMatrix() { view_matrix = glm::lookAt(position, position + GetForward(), GetUp()); }

void Camera::UpdateViewMatrix(const glm::mat4& world_matrix) { view_matrix = glm::inverse(world_matrix); }

void Camera::UpdateProjectionMatrix() {
    auto aspect = (float)width / height;

    if (type == CameraType::Orthographics) {
        auto half_height = ortho_size * 0.5f;
        auto half_width = half_height * aspect;
        projection_matrix = glm::ortho(-half_width, half_width, -half_height, half_height, near, far);
    } else {
        projection_matrix = glm::perspective(glm::radians(fovy), aspect, near, far);
    }
    view_projection_matrix = projection_matrix * view_matrix;
}

glm::vec3 Camera::GetRight() const { return rotation * glm::vec3{1.0f, 0.0f, 0.0f}; }

glm::vec3 Camera::GetUp() const { return rotation * glm::vec3{0.0f, 1.0f, 0.0f}; }

glm::vec3 Camera::GetForward() const { return rotation * glm::vec3{0.0f, 0.0f, -1.0f}; }

}  // namespace glab::rendering
