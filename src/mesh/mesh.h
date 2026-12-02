#pragma once

#include "core/id.h"
#include "core/resource.h"
#include "edit_mesh.h"
#include "rendering/buffer_object.h"
#include "rendering/vertex_layout.h"

namespace glab::mesh {

using MeshID = core::ID<Mesh>;

struct Mesh {
    MeshID id;
    core::MeshAssetID asset_id;
    rendering::VertexLayoutType layout_type{rendering::VertexLayoutType::kDefault};
    rendering::BufferBlock* block{nullptr};
    bool is_dirty{true};
    EditMesh* edit_mesh{nullptr};
};

}  // namespace glab::mesh
