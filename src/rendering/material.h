#pragma once

#include "core/id.h"
#include "rendering/shader_manager.h"
#include "shader.h"

#include <glm/glm.hpp>

namespace glab::rendering {

struct Material;

using MaterialID = core::ID<Material>;

struct Material {
    ShaderType shader_type;
    ShaderFeature features;
    glm::vec4 base_color;
    float metallic;
    float roughness;
    float ambient_strength{0.2f};
    float specular_strength{0.5f};
    float shininess{32.0f};
};

}  // namespace glab::rendering
