#pragma once

#include "core/id.h"

namespace glab::scene {

struct Scene;
struct Node;

using SceneID = core::UID<Scene>;
using NodeID = core::UID<Node>;

}  // namespace glab::scene
