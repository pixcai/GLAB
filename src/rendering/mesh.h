#pragma once

#include "common.h"
#include "geometry/edit_mesh.h"
#include "geometry/geometry.h"
#include "rendering/buffer_object.h"
#include "rendering/vertex_layout.h"
#include "resource.h"

#include <string_view>

namespace glab::rendering {

struct MeshAsset : Asset {
    geometry::Geometry geometry;
};

struct MeshLibrary : ResourceLibrary<Mesh, MeshAsset> {
    static void Init();
    static ResourceHandle Make(std::string_view resource_key);
};

struct Mesh : MeshLibrary::Resource {
    rendering::VertexLayoutType layout_type{rendering::VertexLayoutType::kDefault};
    rendering::BufferBlock* block{nullptr};
    bool is_dirty{true};
    geometry::EditMesh* edit_mesh{nullptr};
};

using MeshID = Mesh::id_type;
using MeshHandle = MeshLibrary::ResourceHandle;

}  // namespace glab::rendering
