#include "common.h"
#include "node.h"

#include <spdlog/spdlog.h>

namespace glab::scene {

Node::Node() : id(NodeID::Generate()) { spdlog::debug("Node(id={})", id); }

Node::~Node() { spdlog::debug("~Node(id={})", id); }

}  // namespace glab::scene
