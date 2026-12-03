#pragma once

#include "core/id.h"
#include "core/resource.h"
#include "geometry/edit_mesh.h"
#include "geometry/geometry.h"
#include "rendering/buffer_object.h"
#include "rendering/vertex_layout.h"

namespace glab::rendering {

struct MeshAsset : core::Asset<MeshAsset> {
    using core::Asset<MeshAsset>::Asset;
    geometry::Geometry geometry;
};

struct Mesh {
    using id_type = core::ID<Mesh>;
    using asset_type = MeshAsset;

    id_type id;
    asset_type::id_type asset_id;
    rendering::VertexLayoutType layout_type{rendering::VertexLayoutType::kDefault};
    rendering::BufferBlock* block{nullptr};
    bool is_dirty{true};
    geometry::EditMesh* edit_mesh{nullptr};
};

using MeshID = Mesh::id_type;

}  // namespace glab::rendering
