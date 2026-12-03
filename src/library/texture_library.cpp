#include "rendering/texture.h"
#include "resource_manager.h"

namespace glab {

TextureHandle ResourceManager::TextureLibrary::Make(std::string name, std::string_view asset_key) {
    auto asset_id = m_store.GetID(asset_key);
    if (!m_store.Contains(asset_id)) {
        return {};
    }
    if (m_names.contains(name)) {
        return {};
    }
    rendering::Texture texture;
    texture.id = id_type::Generate();
    texture.asset_id = asset_id;
    auto [it, ok] = m_entries.try_emplace(texture.id, std::move(texture));
    if (!ok) {
        return {};
    }
    m_names.try_emplace(std::move(name), &it->second);
    return &it->second;
}

}  // namespace glab
