#pragma once

#include <format>
#include <functional>
#include <limits>
#include <utility>

namespace glab::core {

template <typename T>
struct UID {
    using size_type = std::uint32_t;

    static UID Generate() { return {++next_value}; }

    size_type value{};

    bool operator==(const UID& other) const = default;
    bool IsValid() const { return value != size_type(); }

private:
    inline static size_type next_value;
};

template <typename T>
struct ID {
    using index_type = std::uint32_t;

    inline static constexpr index_type INVALID_INDEX{std::numeric_limits<index_type>::max()};

    index_type index{INVALID_INDEX};
    std::uint32_t generation{};

    bool operator==(const ID& other) const = default;
    bool IsValid() const { return index != INVALID_INDEX; }
};

template <typename T>
struct IDAllocator {
    ID<T> Allocate() {
        index_type index;

        if (m_next_index != ID<T>::INVALID_INDEX) {
            index = m_next_index;
            m_next_index = m_slots[index].Occupy();
        } else {
            index = m_slots.size();
            m_slots.emplace_back(true);
        }
        return {index, m_slots[index].generation};
    }

    void Deallocate(ID<T> id) {
        if (!Contains(id)) {
            return;
        }
        m_slots[id.index].Reset(m_next_index);
        m_next_index = id.index;
    }

    bool Contains(ID<T> id) const {
        if (!id.IsValid() || id.index >= m_slots.size()) {
            return false;
        }
        auto& slot = m_slots[id.index];
        return slot.occupied && slot.generation == id.generation;
    }

    void Reset() {
        m_next_index = ID<T>::INVALID_INDEX;
        m_slots.clear();
    }

private:
    using index_type = ID<T>::index_type;

    struct Slot {
        bool occupied{};
        index_type free_index{ID<T>::INVALID_INDEX};
        std::uint32_t generation{};

        index_type Occupy() {
            occupied = true;
            return std::exchange(free_index, ID<T>::INVALID_INDEX);
        }

        void Reset(index_type index) {
            free_index = index;
            ++generation;
            occupied = false;
        }
    };

    std::vector<Slot> m_slots;
    index_type m_next_index{ID<T>::INVALID_INDEX};
};

}  // namespace glab::core

namespace std {

using namespace glab::core;

template <typename T>
struct hash<UID<T>> {
    std::size_t operator()(const UID<T>& id) const noexcept {
        return std::hash<typename UID<T>::size_type>{}(id.value);
    }
};

template <typename T>
struct hash<ID<T>> {
    std::size_t operator()(const ID<T>& id) const noexcept {
        auto h1 = std::hash<typename ID<T>::index_type>{}(id.index);
        auto h2 = std::hash<std::uint32_t>{}(id.generation);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

template <typename T>
struct formatter<UID<T>> : std::formatter<typename UID<T>::size_type> {
    auto format(const UID<T>& id, auto& ctx) const {
        return std::formatter<typename UID<T>::size_type>::format(id.value, ctx);
    }
};

template <typename T>
struct formatter<ID<T>> {
    auto format(const ID<T>& id, auto& ctx) const {
        return std::format_to(ctx.out(), "{}.{}", id.index, id.generation);
    }
};

}  // namespace std
