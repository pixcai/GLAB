#include "rendering/mesh.h"
#include "resource_manager.h"

namespace glab {

ResourceManager::MeshLibrary::ResourceHandle ResourceManager::MeshLibrary::Make(asset_type::id_type asset_id) {
    if (!m_store.Contains(asset_id)) {
        return {};
    }
    rendering::Mesh mesh;
    mesh.id = id_type::Generate();
    mesh.asset_id = asset_id;
    auto [it, ok] = m_entries.try_emplace(mesh.id, std::move(mesh));
    return &it->second;
}

ResourceManager::MeshLibrary::ResourceHandle ResourceManager::MeshLibrary::Make(std::string_view asset_key) {
    return Make(m_store.GetID(asset_key));
}

}  // namespace glab
