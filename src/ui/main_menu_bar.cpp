#include "main_menu_bar.h"

#include <imgui.h>

namespace engine::ui {

void MainMenuBar::Draw() {
    ImGui::BeginMainMenuBar();

    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("Open")) {
        }

        ImGui::EndMenu();
    }

    ImGui::EndMainMenuBar();
}

}  // namespace engine::ui
