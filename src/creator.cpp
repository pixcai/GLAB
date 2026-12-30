#include "creator.h"

#include <filesystem>
#include <memory>
#include <string_view>

#include <GLFW/glfw3.h>
#include <glad/gl.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <spdlog/spdlog.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include "config.h"
#include "ui/editor_shell.h"

namespace engine {

static void OnError(int code, const char* description) {
    SPDLOG_ERROR("GLFW Error({}): {}", code, description);
}

void Creator::Init() {
    glfwSetErrorCallback(OnError);
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, CFG_GL_MAJOR);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, CFG_GL_MINOR);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
}

void Creator::Shutdown() {
    ImGui::DestroyContext();
    glfwTerminate();
}

Creator::Creator(std::string_view title, int width, int height) {
    window_ = glfwCreateWindow(width, height, title.data(), nullptr, nullptr);
    InitWindow();
    InitImGui();
    editor_ = std::make_unique<ui::EditorShell>();
}

Creator::~Creator() {
    editor_.reset();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    glfwDestroyWindow(window_);
}

void Creator::Run() {
    while (!glfwWindowShouldClose(window_)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        editor_->Render();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(window_);
        glfwSwapBuffers(window_);
    }
}

void Creator::InitWindow() {
    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);
    gladLoaderLoadGL();

    auto path = std::filesystem::path(ASSETS_ROOT) / "icon.png";
    GLFWimage image;

    if (auto pixels = stbi_load(path.string().c_str(), &image.width, &image.height, nullptr,
                                STBI_rgb_alpha)) {
        image.pixels = pixels;
        glfwSetWindowIcon(window_, 1, &image);
        stbi_image_free(pixels);
    }
}

void Creator::InitImGui() {
    auto& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
    io.ConfigDpiScaleFonts = true;
    io.ConfigDpiScaleViewports = true;

    auto scale_factor = ImGui_ImplGlfw_GetContentScaleForWindow(window_);
    auto& style = ImGui::GetStyle();
    style.ScaleAllSizes(scale_factor);
    style.FontScaleDpi = scale_factor;

    ImGui_ImplGlfw_InitForOpenGL(window_, true);
    ImGui_ImplOpenGL3_Init(CFG_GLSL_VERSION.data());
}

}  // namespace engine
