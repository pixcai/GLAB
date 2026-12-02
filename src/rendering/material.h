#pragma once

#include "core/id.h"
#include "core/resource.h"
#include "shader.h"

#include <any>
#include <string>
#include <unordered_map>

#include <glm/glm.hpp>

namespace glab::rendering {

struct Material;

using MaterialID = core::ID<Material>;

struct Material {
    MaterialID id;
    core::MaterialAssetID asset_id;
    ShaderID shader_id;
    std::unordered_map<std::string, std::any> overrides;
    glm::vec4 base_color;
    float metallic;
    float roughness;
    float ambient_strength{0.2f};
    float specular_strength{0.5f};
    float shininess{32.0f};
};

}  // namespace glab::rendering
