#include "material.h"

#include <format>
#include <memory>

namespace glab::rendering {

void MaterialLibrary::Init() {
    auto resource = resource_pool.Allocate();
    MaterialAsset asset;

    asset.key = "builtin/principled_bsdf";
    asset.properties = {{"metallic", 0.5f}};

    auto ok = TryEmplace(resource->id, std::move(asset));
    if (!ok) {
        resource_pool.Deallocate(resource->id);
    }
}

MaterialLibrary::ResourceHandle MaterialLibrary::Make(std::string_view resource_key) {
    auto resource = resource_pool.Get(resource_key);
    if (!resource) {
        return nullptr;
    }

    auto instance = instance_pool.Allocate();
    auto material = std::make_unique<Material>();

    material->name = std::format("Material.{}", 0);
    material->id = instance->id;
    material->resource_id = resource->id;

    instance->data = std::move(material);

    return instance->data.get();
}

}  // namespace glab::rendering
