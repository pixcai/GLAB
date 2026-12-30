#include "mesh.h"

namespace engine::rendering {

Mesh::Mesh() {}

Mesh::~Mesh() {}

void Mesh::Draw() { render_mesh_.Draw(); }

}  // namespace engine::rendering
