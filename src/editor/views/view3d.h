#pragma once

#include "editor/editor_context.h"
#include "editor/editor_ui.h"
#include "rendering/camera.h"
#include "rendering/renderer.h"

namespace glab::editor {

struct View3D : public EditorUI {
    View3D(EditorContext& context);
    ~View3D();

    void Render(EditorContext& context) override;

private:
    void UpdateCameraInput(rendering::Camera& camera);
    void DrawAddContextMenu();
    void DrawObjectContextMenu();

    rendering::Renderer m_renderer;
};

}  // namespace glab::editor
