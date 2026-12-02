#include "rendering/texture.h"
#include "resource_manager.h"

#include <unordered_map>

namespace glab {

rendering::Texture* TextureManager::Get(rendering::TextureID id) {
    if (auto it = m_textures.find(id); it != m_textures.end()) {
        return &it->second;
    }
    return nullptr;
}

rendering::Texture* TextureManager::Create(core::TextureAssetID asset_id) {
    auto& store = GetStore();
    auto asset = store.Get(asset_id);
    if (!asset) {
        return nullptr;
    }
    auto id = rendering::TextureID::Generate();
    m_textures.try_emplace(id);
    store.Incref(asset_id);
    return Get(id);
}

void TextureManager::Destroy(rendering::TextureID id) {
    if (auto texture = Get(id); texture != nullptr) {
        if (GetStore().Deref(texture->asset_id) <= 0) {
            m_textures.erase(id);
        }
    }
}

}  // namespace glab
