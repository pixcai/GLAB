#pragma once

namespace engine::ui {

class Element {
public:
    virtual ~Element() = default;
    virtual void Draw() = 0;
};

}  // namespace engine::ui
