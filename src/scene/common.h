#pragma once

#include "core/id.h"

namespace glab::scene {

struct Scene;
struct Node;

using SceneID = core::ID<Scene>;
using NodeID = core::ID<Node>;

}  // namespace glab::scene
