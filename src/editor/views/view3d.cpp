#include "editor/editor_ui.h"
#include "rendering/compositor.h"
#include "resource_factory.h"
#include "scene/camera_controller.h"
#include "scene/components/mesh_component.h"
#include "scene/scene_manager.h"
#include "view3d.h"

#include <imgui.h>

namespace glab::editor {

namespace {

GLsizei last_width = 0;
GLsizei last_height = 0;

}  // namespace

View3D::View3D(EditorContext& context) : EditorUI(context), m_compositor(*context.render_context) {
    auto& scene = context.scene_manager->GetActiveScene();
    auto node = scene.CreateNode();

    node.Add<scene::MeshComponent>(
        {ResourceFactory::CreateCube(2.0f), ResourceFactory::CreateMaterial(rendering::ShaderType::kPhong)});
    scene.AddNode(std::move(node));
}

View3D::~View3D() {}

void View3D::Render(EditorContext& context) {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    if (ImGui::Begin("View3D", &visible)) {
        auto size = ImGui::GetContentRegionAvail();
        auto width = static_cast<GLsizei>(size.x);
        auto height = static_cast<GLsizei>(size.y);

        auto& scene = context.scene_manager->GetActiveScene();
        auto& camera = scene.GetActiveCamera();

        if (width != last_width || height != last_height) {
            last_width = width;
            last_height = height;

            camera.width = width;
            camera.height = height;
            camera.UpdateProjectionMatrix();
            context.render_context->width = width;
            context.render_context->height = height;
            m_compositor.Resize(width, height);
        }
        UpdateCameraInput(camera);
        m_compositor.BeginFrame();
        m_compositor.Render(scene);
        m_compositor.EndFrame();
        ImGui::Image(m_compositor.GetTexture(), size, ImVec2(0.0f, 1.0f), ImVec2(1.0f, 0.0f));
    }
    ImGui::End();
    ImGui::PopStyleVar();
}

void View3D::UpdateCameraInput(scene::Camera& camera) {
    if (!ImGui::IsWindowHovered() || !ImGui::GetIO().WantCaptureMouse) {
        return;
    }

    auto rotating = ImGui::IsMouseDragging(ImGuiMouseButton_Middle);
    auto panning = ImGui::IsMouseDragging(ImGuiMouseButton_Right);

    if (rotating || panning) {
        auto delta = ImGui::GetIO().MouseDelta;
        scene::OrbitController controller{camera};

        if (rotating) {
            controller.Rotate(delta.x, delta.y);
        }
        if (panning) {
            controller.Pan(delta.x, delta.y);
        }
    }
    if (auto zoom = ImGui::GetIO().MouseWheel; zoom != 0.0f) {
        scene::OrbitController controller{camera};
        controller.Zoom(zoom);
    }
}

}  // namespace glab::editor
