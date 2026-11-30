#pragma once

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace glab::rendering {

enum class CameraType {
    Perspective,
    Orthographics,
};

struct Camera {
    CameraType type{CameraType::Perspective};

    glm::vec3 position{0.0f, 0.0f, 0.0f};
    float distance{0.0f};
    glm::quat rotation{1.0f, 0.0f, 0.0f, 0.0f};

    float near{0.01f};
    float far{1000.0f};

    // Perspective camera fields
    float fovy{45.0f};
    int width{1920}, height{1080};

    // Orthographics camera fields
    float ortho_size{10.0f};

    glm::mat4 view_matrix{1.0f};
    glm::mat4 projection_matrix{1.0f};
    glm::mat4 view_projection_matrix{1.0f};

    Camera();

    void UpdateViewMatrix();
    void UpdateViewMatrix(const glm::mat4& world_matrix);
    void UpdateProjectionMatrix();

    glm::vec3 GetRight() const;
    glm::vec3 GetUp() const;
    glm::vec3 GetForward() const;
};

}  // namespace glab::rendering
