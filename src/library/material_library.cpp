#include "rendering/material.h"
#include "resource_manager.h"

#include <unordered_map>

namespace glab {

rendering::Material* MaterialManager::Get(rendering::MaterialID id) {
    if (auto it = m_materials.find(id); it != m_materials.end()) {
        return &it->second;
    }
    return nullptr;
}

rendering::Material* MaterialManager::Create(core::MaterialAssetID asset_id) {
    auto& store = GetStore();
    auto asset = store.Get(asset_id);
    if (!asset) {
        return nullptr;
    }
    auto id = rendering::MaterialID::Generate();
    m_materials.try_emplace(id, id);
    store.Incref(asset_id);
    return Get(id);
}

void MaterialManager::Destroy(rendering::MaterialID id) {
    if (auto material = Get(id); material != nullptr) {
        if (GetStore().Deref(material->asset_id) <= 0) {
            m_materials.erase(id);
        }
    }
}

}  // namespace glab
