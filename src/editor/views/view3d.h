#pragma once

#include "editor/editor_context.h"
#include "editor/editor_ui.h"
#include "rendering/compositor.h"
#include "scene/camera.h"

namespace glab::editor {

struct View3D : public EditorUI {
    View3D(EditorContext& context);
    ~View3D();

    void Render(EditorContext& context) override;

private:
    void UpdateCameraInput(scene::Camera& camera);
    void DrawAddContextMenu();
    void DrawObjectContextMenu();

    rendering::Compositor m_compositor;
};

}  // namespace glab::editor
