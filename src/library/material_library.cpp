#include "rendering/material.h"
#include "resource_manager.h"

namespace glab {

void ResourceManager::MaterialLibrary::Init() {
    asset_type asset;
    asset.key = "builtin/pricipled_bsdf";
    Add(std::move(asset));
}

MaterialHandle ResourceManager::MaterialLibrary::Make(std::string name, std::string_view asset_key) {
    auto asset_id = m_store.GetID(asset_key);
    if (!m_store.Contains(asset_id)) {
        return {};
    }
    if (m_names.contains(name)) {
        return {};
    }
    rendering::Material material;
    material.id = id_type::Generate();
    material.asset_id = asset_id;
    auto [it, ok] = m_entries.try_emplace(material.id, std::move(material));
    if (!ok) {
        return {};
    }
    m_names.try_emplace(std::move(name), &it->second);
    return &it->second;
}

}  // namespace glab
