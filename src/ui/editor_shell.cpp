#include "editor_shell.h"

#include <memory>

#include <imgui.h>

#include "main_menu_bar.h"
#include "view3d/view3d.h"

namespace engine::ui {

EditorShell::EditorShell() {
    elements_.emplace_back(std::make_unique<MainMenuBar>());
    elements_.emplace_back(std::make_unique<View3D>());
}

EditorShell::~EditorShell() {}

void EditorShell::Render() {
    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(),
                                 ImGuiDockNodeFlags_PassthruCentralNode);

    for (auto& element : elements_) {
        element->Draw();
    }
}

}  // namespace engine::ui
