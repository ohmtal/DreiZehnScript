//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// ArenaAllocator GarbageList
// auto detect / cast delete or free
//-----------------------------------------------------------------------------
#pragma once

#include <vector>
#include <cinttypes>

namespace DreiZehn {

struct ArenaAllocator {

    ArenaAllocator() = default;
    ArenaAllocator(const ArenaAllocator&) = delete;
    ArenaAllocator& operator=(const ArenaAllocator&) = delete;

    ArenaAllocator(ArenaAllocator&&) noexcept = default;
    ArenaAllocator& operator=(ArenaAllocator&&) noexcept = default;


    struct Entry {
        void* ptr;
        void(*deleteFn)(void*);
    };
    std::vector<Entry> objects;
    // ----------------------------------------------------
    template <typename T>
    size_t Add(T* obj) {
        objects.push_back({
            static_cast<void*>(obj), [](void* p) {
                delete static_cast<T*>(p);
            }
        });
        return objects.size() - 1;
    }
    // ----------------------------------------------------
    // Handle with care!!
    void Clear() {
        for (auto& it = objects.rbegin(); it != objects.rend(); ++it) {
            if (it->ptr) {
                it->deleteFn(it->ptr);
            }
        }
        objects.clear();
    }
    // ----------------------------------------------------
    ~ArenaAllocator() {
        Clear();
    }
};


} //namespace
