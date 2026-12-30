set_languages("cxx23")

add_rules("mode.debug", "mode.release")
add_rules("plugin.compile_commands.autoupdate", {outputdir = "$(builddir)"})

add_requires("imgui v1.93.0-docking", {configs = {opengl3 = true, glfw = true}})
add_requires("glad", {configs = {profile = "core"}})
add_requires("imguizmo", "imgui-file-dialog", "glfw", "glm", "stb", "spdlog", "fastgltf")

add_defines('PROJECT_ROOT="' .. path.unix(os.projectdir()) .. '"')
add_defines('ASSETS_ROOT="' .. path.unix(path.join(os.projectdir(), 'assets')) .. '"')
add_defines("GLFW_INCLUDE_NONE")
add_defines("SPDLOG_USE_STD_FORMAT", "SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_TRACE")

target("GLAB")
    set_kind("binary")
    add_files("src/**.cpp")
    add_includedirs("src")
    add_packages("imgui", "imguizmo", "imgui-file-dialog", "glad", "glfw", "glm", "stb", "spdlog", "fastgltf")
