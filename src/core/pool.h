#pragma once

#include "id.h"

#include <memory>
#include <vector>

namespace glab::core {

template <typename T, typename K = T>
class Pool {
public:
    using id_type = ID<K>;

    struct Item {
        id_type id;
        std::unique_ptr<T> data;
    };

    Item* Get(id_type id) {
        if (!m_id_allocator.Contains(id)) {
            return nullptr;
        }
        return &m_items[id.index];
    }

    const Item* Get(id_type id) const {
        if (!m_id_allocator.Contains(id)) {
            return nullptr;
        }
        return &m_items[id.index];
    }

    Item* Allocate() {
        auto id = m_id_allocator.Allocate();

        if (id.index < m_items.size()) {
            m_items[id.index].id = id;
        } else {
            m_items.emplace_back(id);
        }
        return &m_items[id.index];
    }

    void Deallocate(id_type id) {
        if (!Contains(id)) {
            return;
        }
        m_items[id.index].data = nullptr;
        m_id_allocator.Deallocate(id);
    }

    bool Contains(id_type id) const { return m_id_allocator.Contains(id); }

    void Clear() {
        m_items.clear();
        m_id_allocator.Reset();
    }

private:
    IDAllocator<K> m_id_allocator;
    std::vector<Item> m_items;
};

}  // namespace glab::core
