#include "rendering/texture.h"
#include "resource_manager.h"

namespace glab {

ResourceManager::TextureLibrary::ResourceHandle ResourceManager::TextureLibrary::Make(asset_type::id_type asset_id) {
    if (!m_store.Contains(asset_id)) {
        return {};
    }
    rendering::Texture texture;
    texture.id = id_type::Generate();
    texture.asset_id = asset_id;
    auto [it, ok] = m_entries.try_emplace(texture.id, std::move(texture));
    return &it->second;
}

ResourceManager::TextureLibrary::ResourceHandle ResourceManager::TextureLibrary::Make(std::string_view asset_key) {
    return Make(m_store.GetID(asset_key));
}

}  // namespace glab
