//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// ElfStorage :: borrowed from ElfScript but enhanced
//-----------------------------------------------------------------------------
#pragma once
#include <cinttypes>
#include <unordered_map>

namespace DreiZehn {

    struct IElfStorage {
        virtual ~IElfStorage() = default;
        virtual void retain(uint32_t id) = 0;
        virtual void release(uint32_t id) = 0;
        virtual void clear() = 0;
    };

    template <typename T, void (*UnloadFunc)(T&) = nullptr>
    struct ElfStorage : public IElfStorage {
        struct Entry {
            T data;
            uint32_t refCount = 0;
        };

        uint32_t mId = 0;
        std::unordered_map<uint32_t, Entry> mMap;

        uint32_t add(const T& item, uint32_t initialRef = 0) {
            uint32_t newId = ++mId;
            mMap.emplace(newId, Entry{item, initialRef});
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
            if (it != mMap.end()) {
                if (it->second.refCount > 0) {
                    it->second.refCount--;
                }
                if (it->second.refCount == 0) {
                    if constexpr (UnloadFunc != nullptr) {
                        UnloadFunc(it->second.data);
                    }
                    mMap.erase(it);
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
    // ------------------------------------------------------------------------
    // ------------------------------------------------------------------------
    class NativeStructRegistry {
    public:
        static void registerStorage(uint16_t typeId, IElfStorage* storage) {
            getStorages()[typeId] = storage;
        }

        static void retainValue(uint64_t packedPayload) {
            uint16_t typeId = static_cast<uint16_t>(packedPayload >> 32);
            uint32_t id     = static_cast<uint32_t>(packedPayload);
            if (auto* storage = findStorage(typeId)) storage->retain(id);
        }

        static void releaseValue(uint64_t packedPayload) {
            uint16_t typeId = static_cast<uint16_t>(packedPayload >> 32);
            uint32_t id     = static_cast<uint32_t>(packedPayload);
            if (auto* storage = findStorage(typeId)) storage->release(id);
        }

    private:
        static IElfStorage* findStorage(uint16_t typeId) {
            auto& map = getStorages();
            auto it = map.find(typeId);
            return (it != map.end()) ? it->second : nullptr;
        }

        static std::unordered_map<uint16_t, IElfStorage*>& getStorages() {
            static std::unordered_map<uint16_t, IElfStorage*> storages;
            return storages;
        }
    };

}
