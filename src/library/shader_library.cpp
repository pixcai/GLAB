#include "rendering/shader.h"
#include "resource_manager.h"

namespace glab {

ResourceManager::ShaderLibrary::ResourceHandle ResourceManager::ShaderLibrary::Get(std::string_view asset_key,
                                                                                   int features) {
    auto asset_id = m_store.GetID(asset_key);
    if (!m_store.Contains(asset_id)) {
        return {};
    }
    rendering::Shader shader{1};
    shader.id = id_type::Generate();
    shader.asset_id = asset_id;
    auto [it, ok] = m_entries.try_emplace(shader.id, std::move(shader));
    return &it->second;
}

}  // namespace glab
