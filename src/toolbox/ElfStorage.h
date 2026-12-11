//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// ElfStorage :: borrowed from ElfScript bit with reference counter for GC
//-----------------------------------------------------------------------------
#pragma once
#include <cinttypes>
#include <unordered_map>
#include "Tools.h"

namespace DreiZehn {

    struct IElfStorage {
        virtual ~IElfStorage() = default;
        virtual void retain(uint32_t id) = 0;
        virtual void release(uint32_t id) = 0;
        virtual void sweep(uint64_t curTime, uint64_t maxAgeMs) = 0;
        virtual void clear() = 0;
    };

    template <typename T, void (*UnloadFunc)(T&) = nullptr>
    struct ElfStorage : public IElfStorage {
        struct Entry {
            T data;
            int32_t refCount = 0;
            uint64_t creationTime = 0;
        };

        uint32_t mId = 0;
        std::unordered_map<uint32_t, Entry> mMap;

        uint32_t add(const T& item) {
            uint32_t newId = ++mId;
            mMap.emplace(newId, Entry{item, 0, Tools::time_since_start_milliseconds()});
            return newId;
        }

        T* get(uint32_t id) {
            auto it = mMap.find(id);
            return (it != mMap.end()) ? &it->second.data : nullptr;
        }

        void retain(uint32_t id) override {
            auto it = mMap.find(id);
            if (it != mMap.end()) {
                it->second.refCount++;
            }
        }

        void release(uint32_t id) override {
            auto it = mMap.find(id);
            if (it != mMap.end() && it->second.refCount > 0) {
                it->second.refCount--;
            }
        }

        void sweep(uint64_t curTime, uint64_t maxAgeMs) override {
            for (auto it = mMap.begin(); it != mMap.end(); ) {
                if (it->second.refCount < 1 && (curTime - it->second.creationTime) > maxAgeMs) {
                    if constexpr (UnloadFunc != nullptr) {
                        UnloadFunc(it->second.data);
                    }
                    it = mMap.erase(it);
                } else {
                    ++it;
                }
            }
        }

        void clear() override {
            if constexpr (UnloadFunc != nullptr) {
                for (auto& [key, entry] : mMap) {
                    UnloadFunc(entry.data);
                }
            }
            mMap.clear();
            mId = 0;
        }
    };

    // -----------------------------------------------------------------------
}
