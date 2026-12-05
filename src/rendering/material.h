#pragma once

#include "common.h"
#include "resource.h"

#include <any>
#include <string>
#include <string_view>
#include <unordered_map>

#include <glm/glm.hpp>

namespace glab::rendering {

enum class MaterialModel {
    Principled,
    Unlit,
};

struct MaterialAsset : Asset {
    std::unordered_map<std::string, std::any> properties;
};

struct MaterialLibrary : ResourceLibrary<Material, MaterialAsset> {
    static void Init();
    static ResourceHandle Make(std::string_view resource_key);
};

struct Material : MaterialLibrary::Resource {
    std::unordered_map<std::string, std::any> overrides;
    MaterialModel model{MaterialModel::Principled};
};

using MaterialID = Material::id_type;
using MaterialHandle = MaterialLibrary::ResourceHandle;

}  // namespace glab::rendering
