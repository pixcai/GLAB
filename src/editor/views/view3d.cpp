#include "editor/editor_ui.h"
#include "rendering/render_context.h"
#include "rendering/renderer.h"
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

View3D::View3D(EditorContext& context) : EditorUI(context), m_renderer(*context.render_context) {
    auto& scene = context.scene_manager->GetActiveScene();
    auto node = scene.CreateNode();

    node.Add<scene::MeshComponent>(
        {ResourceFactory::CreateCube(), ResourceFactory::CreateMaterial(rendering::ShaderType::kPhong)});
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
            m_renderer.Resize(width, height);
        }
        DrawAddContextMenu();
        DrawObjectContextMenu();
        UpdateCameraInput(camera);
        m_renderer.BeginFrame();
        m_renderer.Render(scene, camera);
        m_renderer.EndFrame();
        ImGui::Image(m_renderer.GetTextureID(), size, ImVec2(0.0f, 1.0f), ImVec2(1.0f, 0.0f));
    }
    ImGui::End();
    ImGui::PopStyleVar();
}

void View3D::UpdateCameraInput(rendering::Camera& camera) {
    if (!(ImGui::IsWindowHovered() && ImGui::GetIO().WantCaptureMouse)) {
        return;
    }
    if (ImGui::IsMouseDragging(ImGuiMouseButton_Middle)) {
        auto delta = ImGui::GetIO().MouseDelta;
        scene::OrbitController controller{camera};

        if (ImGui::GetIO().KeyShift) {
            controller.Pan(delta.x, delta.y);
        } else {
            controller.Rotate(delta.x, delta.y);
        }
    }
    if (auto zoom = ImGui::GetIO().MouseWheel; zoom != 0.0f) {
        scene::OrbitController controller{camera};
        controller.Zoom(zoom);
    }
}

void View3D::DrawAddContextMenu() {
    if (ImGui::IsWindowFocused() && !ImGui::GetIO().WantTextInput && ImGui::IsWindowHovered() &&
        ImGui::IsKeyPressed(ImGuiKey_A) && ImGui::GetIO().KeyShift) {
        ImGui::SetNextWindowPos(ImGui::GetMousePos());
        ImGui::OpenPopup("View3DAddContextMenu");
    }

    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(16.0f, 8.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(16.0f, 8.0f));

    if (ImGui::BeginPopup("View3DAddContextMenu")) {
        ImGui::SeparatorText("Add");
        if (ImGui::BeginMenu("Mesh")) {
            if (ImGui::MenuItem("Cube")) {
            }
            if (ImGui::MenuItem("Sphere")) {
            }
            if (ImGui::MenuItem("Cylinder")) {
            }
            if (ImGui::MenuItem("Torus")) {
            }
            ImGui::EndMenu();
        }
        ImGui::Separator();
        if (ImGui::BeginMenu("Light")) {
            if (ImGui::MenuItem("Sun")) {
            }
            ImGui::EndMenu();
        }
        ImGui::EndPopup();
    }
    ImGui::PopStyleVar(2);
}

void View3D::DrawObjectContextMenu() {
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(16.0f, 8.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(16.0f, 8.0f));
    if (ImGui::BeginPopupContextWindow("View3DObjectContextMenu")) {
        ImGui::SeparatorText("Object");
        if (ImGui::MenuItem("Shade Smooth")) {
        }
        if (ImGui::MenuItem("Shade Flat")) {
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Delete")) {
        }
        ImGui::EndPopup();
    }
    ImGui::PopStyleVar(2);
}

}  // namespace glab::editor
