#include "render_queue.h"

namespace glab::rendering {

void RenderQueue::Submit(RenderCommand command) { m_commands.emplace_back(std::move(command)); }

void RenderQueue::Sort() {}

}  // namespace glab::rendering
