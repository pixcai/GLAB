#pragma once

#include <memory>
#include <vector>

namespace engine::ui {

class Element;

class EditorShell {
public:
    EditorShell();
    ~EditorShell();

    void Render();

private:
    std::vector<std::unique_ptr<Element>> elements_;
};

}  // namespace engine::ui
