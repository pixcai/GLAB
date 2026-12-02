#pragma once

#include "id.h"
#include "mesh/geometry.h"

#include <any>
#include <filesystem>
#include <string>
#include <unordered_map>

#include <glad/gl.h>

namespace glab::core {

enum class ResourceStatus {
    Loading,
    Ready,
    Unloaded,
};

template <typename AssetT>
struct Resource {
    AssetT asset;
    int ref_count{0};
    ResourceStatus status{ResourceStatus::Ready};
};

struct IAsset {
    std::string key;
    virtual ~IAsset() = default;
};

struct MeshAsset : public IAsset {
    mesh::Geometry geometry;
};

struct MaterialAsset : public IAsset {
    std::unordered_map<std::string, std::any> params;
};

struct TextureAsset : public IAsset {
    std::filesystem::path path;
};

struct ShaderAsset : public IAsset {
    std::unordered_map<GLenum, std::filesystem::path> stages;
};

using MeshAssetID = SlotID<MeshAsset>;
using MaterialAssetID = SlotID<MaterialAsset>;
using TextureAssetID = SlotID<TextureAsset>;
using ShaderAssetID = SlotID<ShaderAsset>;

}  // namespace glab::core
