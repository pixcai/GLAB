#include "geometry/geometry_helpers.h"
#include "rendering/mesh.h"
#include "resource_manager.h"

namespace glab {

void ResourceManager::MeshLibrary::Init() {
    asset_type asset;
    asset.key = "builtin/cube";
    asset.geometry = geometry::GeometryHelpers::MakeCube(2.0f);
    Add(std::move(asset));
}

MeshHandle ResourceManager::MeshLibrary::Make(std::string name, std::string_view asset_key) {
    auto asset_id = m_store.GetID(asset_key);
    if (!m_store.Contains(asset_id)) {
        return {};
    }
    if (m_names.contains(name)) {
        return {};
    }
    rendering::Mesh mesh;
    mesh.id = id_type::Generate();
    mesh.asset_id = asset_id;
    auto [it, ok] = m_entries.try_emplace(mesh.id, std::move(mesh));
    if (!ok) {
        return {};
    }
    m_names.try_emplace(std::move(name), &it->second);
    return &it->second;
}

}  // namespace glab
