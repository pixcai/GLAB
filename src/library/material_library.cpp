#include "rendering/material.h"
#include "resource_manager.h"

namespace glab {

ResourceManager::MaterialLibrary::ResourceHandle ResourceManager::MaterialLibrary::Make(asset_type::id_type asset_id) {
    if (!m_store.Contains(asset_id)) {
        return {};
    }
    rendering::Material material;
    material.id = id_type::Generate();
    material.asset_id = asset_id;
    auto [it, ok] = m_entries.try_emplace(material.id, std::move(material));
    return &it->second;
}

ResourceManager::MaterialLibrary::ResourceHandle ResourceManager::MaterialLibrary::Make(std::string_view asset_key) {
    return Make(m_store.GetID(asset_key));
}

}  // namespace glab
