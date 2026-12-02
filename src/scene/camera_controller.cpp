#include "camera_controller.h"
#include "rendering/camera.h"

#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

namespace glab::scene {

OrbitController::OrbitController(rendering::Camera& camera) : camera(camera) {
    auto forward = camera.GetForward();
    target = camera.position + forward * camera.distance;
    yaw = glm::degrees(std::atan2(-forward.x, -forward.z));
    pitch = glm::degrees(std::asin(glm::clamp(forward.y, -1.0f, 1.0f)));
}

void OrbitController::Rotate(float dx, float dy) {
    yaw -= dx * rotate_sensitivity;
    pitch -= dy * rotate_sensitivity;
    pitch = glm::clamp(pitch, -89.0f, 89.0f);
    Update();
}

void OrbitController::Pan(float dx, float dy) {
    float world_per_pixel;

    if (camera.type == rendering::CameraType::Perspective) {
        world_per_pixel = 2.0f * camera.distance * glm::tan(glm::radians(camera.fovy) * 0.5) / camera.height;
    } else {
        world_per_pixel = camera.ortho_size / camera.height;
    }
    auto right = camera.rotation * glm::vec3{1.0f, 0.0f, 0.0f};
    auto up = camera.rotation * glm::vec3{0.0f, 1.0f, 0.0f};

    target += (-right * dx + up * dy) * world_per_pixel;
    Update();
}

void OrbitController::Zoom(float delta) {
    camera.distance *= std::exp(-delta * zoom_sensitivity);
    camera.distance = glm::clamp(camera.distance, camera.near, camera.far);
    Update();
}

void OrbitController::Update() {
    auto yaw_value = glm::angleAxis(glm::radians(yaw), glm::vec3{0.0f, 1.0f, 0.0});
    auto pitch_value = glm::angleAxis(glm::radians(pitch), glm::vec3{1.0f, 0.0f, 0.0f});
    auto rotation = glm::normalize(yaw_value * pitch_value);

    camera.rotation = rotation;
    camera.position = target - camera.GetForward() * camera.distance;
    camera.UpdateViewMatrix();
}

}  // namespace glab::scene
