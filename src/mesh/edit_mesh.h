#pragma once

#include "core/id.h"

namespace glab::mesh {

struct Mesh;
struct EditMesh;

using EditMeshID = core::ID<EditMesh>;

struct EditMesh {
    EditMeshID id;
    Mesh* mesh;
};

}  // namespace glab::mesh
