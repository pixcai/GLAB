#pragma once

#include "core/id.h"

namespace glab::geometry {

struct Mesh;
struct EditMesh;

using EditMeshID = core::ID<EditMesh>;

struct EditMesh {
    EditMeshID id;
    Mesh* mesh;
};

}  // namespace glab::geometry
