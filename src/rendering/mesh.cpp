#include "geometry/geometry_helpers.h"
#include "mesh.h"

#include <format>

namespace glab::rendering {

void MeshLibrary::Init() {
    auto resource = resource_pool.Allocate();
    MeshAsset asset;

    asset.key = "builtin/cube";
    asset.geometry = geometry::GeometryHelpers::MakeCube(2.0f);

    auto ok = TryEmplace(resource->id, std::move(asset));
    if (!ok) {
        resource_pool.Deallocate(resource->id);
    }
}

MeshLibrary::ResourceHandle MeshLibrary::Make(std::string_view resource_key) {
    auto resource = resource_pool.Get(resource_key);
    if (!resource) {
        return nullptr;
    }

    auto instance = instance_pool.Allocate();
    auto mesh = std::make_unique<Mesh>();

    mesh->name = std::format("Mesh.{}", 0);
    mesh->id = instance->id;
    mesh->resource_id = resource->id;

    instance->data = std::move(mesh);

    return instance->data.get();
}

}  // namespace glab::rendering
