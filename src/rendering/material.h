#pragma once

#include "core/id.h"
#include "core/resource.h"

#include <any>
#include <string>
#include <unordered_map>

#include <glm/glm.hpp>

namespace glab::rendering {

struct MaterialAsset : core::Asset<MaterialAsset> {
    std::unordered_map<std::string, std::any> properties;
};

enum class MaterialModel {
    Principled,
    Unlit,
};

struct Material {
    using id_type = core::ID<Material>;
    using asset_type = MaterialAsset;

    id_type id;
    asset_type::id_type asset_id;
    MaterialModel model{MaterialModel::Principled};
    std::unordered_map<std::string, std::any> overrides;
    glm::vec4 base_color;
    float metallic;
    float roughness;
    float ambient_strength{0.2f};
    float specular_strength{0.5f};
    float shininess{32.0f};
};

using MaterialID = Material::id_type;

}  // namespace glab::rendering
