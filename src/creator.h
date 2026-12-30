#pragma once

#include <memory>
#include <string_view>

#include <GLFW/glfw3.h>

#include "ui/editor_shell.h"

namespace engine {

class Creator {
public:
    static void Init();
    static void Shutdown();

public:
    Creator(std::string_view title, int width, int height);
    ~Creator();

    void Run();

private:
    void InitWindow();
    void InitImGui();

private:
    GLFWwindow* window_{nullptr};
    std::unique_ptr<ui::EditorShell> editor_;
};

}  // namespace engine
