#pragma once

#include "rendering/camera.h"

#include <glm/glm.hpp>

namespace glab::scene {

struct OrbitController {
    OrbitController(rendering::Camera& camera);

    void Rotate(float dx, float dy);
    void Pan(float dx, float dy);
    void Zoom(float delta);

    rendering::Camera& camera;

    glm::vec3 target;
    float yaw{0.0f}, pitch{0.0f};
    float rotate_sensitivity{0.15f}, zoom_sensitivity{0.15f};

private:
    void Update();
};

}  // namespace glab::scene
