#pragma once

#include <memory>

#include "forward.h"

namespace engine::rendering {

class Scene {
public:
    Scene();
    ~Scene();

    void Add(std::shared_ptr<Object> object);
    void Remove(ObjectID id);
    std::shared_ptr<Object> Find();
    const std::shared_ptr<Object> Find() const;

private:
    std::shared_ptr<Object> root_;
};

}  // namespace engine::rendering
