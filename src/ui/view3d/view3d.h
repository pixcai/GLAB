#pragma once

#include "ui/element.h"

namespace engine::ui {

class View3D : public Element {
public:
    void Draw() override;
};

}  // namespace engine::ui
