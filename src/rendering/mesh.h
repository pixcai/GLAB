#pragma once

#include <memory>

#include "math/geometry.h"
#include "render_mesh.h"

namespace engine::rendering {

class Mesh {
public:
    Mesh();
    ~Mesh();

    void Draw();

public:
    std::shared_ptr<math::Geometry> geometry;

private:
    RenderMesh render_mesh_;
};

}  // namespace engine::rendering
