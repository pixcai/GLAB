#pragma once

#include <format>
#include <functional>
#include <limits>

namespace glab::core {

template <typename T>
struct ID {
    using size_type = std::uint32_t;

    static ID Generate() { return {++next_value}; }

    size_type value{0};

    bool operator==(const ID& other) const = default;

    void Reset() { value = 0; }
    bool IsValid() const { return value != 0; }

private:
    inline static size_type next_value{0};
};

template <typename T>
struct SlotID {
    using Index = std::uint32_t;
    using Generation = std::uint32_t;

    static constexpr Index kInvalidIndex = std::numeric_limits<Index>::max();

    Index index{kInvalidIndex};
    Generation generation{0};

    bool operator==(const SlotID& other) const = default;

    bool IsValid() const { return index != kInvalidIndex; }
};

template <typename T>
struct IDPool {
    using Index = SlotID<T>::Index;
    using Generation = SlotID<T>::Generation;

    ID<T> Allocate() {
        Index index;

        if (m_next_index != SlotID<T>::kInvalidIndex) {
            index = m_next_index;

            auto& slot = m_slots[index];

            m_next_index = slot.next_index;
            slot.next_index = SlotID<T>::kInvalidIndex;
            slot.occupied = true;
        } else {
            index = m_slots.size();
            m_slots.emplace_back(true);
        }
        return {index, m_slots[index].generation};
    }

    void Deallocate(SlotID<T> id) {
        if (!Contains(id)) {
            return;
        }

        auto& slot = m_slots[id.index];

        slot.occupied = false;
        slot.next_index = m_next_index;
        ++slot.generation;
        m_next_index = id.index;
    }

    bool Contains(SlotID<T> id) const {
        if (!id.IsValid() || id.index >= m_slots.size()) {
            return false;
        }
        auto& slot = m_slots[id.index];
        return slot.occupied && slot.generation == id.generation;
    }

private:
    struct Slot {
        bool occupied{false};
        Index next_index{SlotID<T>::kInvalidIndex};
        Generation generation{0};
    };

    std::vector<Slot> m_slots;
    Index m_next_index{SlotID<T>::kInvalidIndex};
};

namespace id_tag {

struct Event;
struct Resource;

};  // namespace id_tag

using EventID = ID<id_tag::Event>;
using ResourceID = ID<id_tag::Resource>;

}  // namespace glab::core

template <typename T>
struct std::hash<glab::core::ID<T>> {
    std::size_t operator()(const glab::core::ID<T>& id) const noexcept {
        return std::hash<typename glab::core::ID<T>::size_type>{}(id.value);
    }
};

template <typename T>
struct std::hash<glab::core::SlotID<T>> {
    std::size_t operator()(const glab::core::SlotID<T>& id) const noexcept {
        auto h1 = std::hash<typename glab::core::SlotID<T>::Index>{}(id.index);
        auto h2 = std::hash<typename glab::core::SlotID<T>::Generation>{}(id.generation);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

template <typename T>
struct std::formatter<glab::core::ID<T>> : std::formatter<typename glab::core::ID<T>::size_type> {
    auto format(const glab::core::ID<T>& id, auto& ctx) const {
        return std::formatter<typename glab::core::ID<T>::size_type>::format(id.value, ctx);
    }
};

template <typename T>
struct std::formatter<glab::core::SlotID<T>> {
    auto format(const glab::core::SlotID<T>& id, auto& ctx) const {
        return std::format_to(ctx.out(), "{}:{}", id.index, id.generation);
    }
};
