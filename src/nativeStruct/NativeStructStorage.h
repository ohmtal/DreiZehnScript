//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// StructStorage
//-----------------------------------------------------------------------------
#pragma once
#include <cinttypes>
#include <vector>
#include <unordered_map>
#include <type_traits>
#include "toolbox/Tools.h"
#include "core/Types.h"

namespace DreiZehn {

    struct INativeStructStorage {
        virtual ~INativeStructStorage() = default;
        virtual void retain(uint32_t id) = 0;
        virtual void release(uint32_t id) = 0;
        virtual void sweep(uint64_t curTime, uint64_t maxAgeMs) = 0;
        virtual void clear() = 0;
        virtual void printStats(const char* typeName, uint16_t typeId) const = 0;
        virtual uint32_t cloneFromPtr(const void* srcPtr) = 0;
        virtual bool canClone() const { return false; }
        virtual bool destroy(uint32_t id) = 0;

        virtual void* getRawPtr(uint32_t id) = 0;
    };

    template <typename T, void (*UnloadFunc)(T&) = nullptr>
    struct NativeStructStorage : public INativeStructStorage {
        struct Entry {
            T data;
            int32_t refCount = 0;
            uint64_t creationTime = 0;
            uint16_t generation = 1;
            bool isActive = false;
            bool isOwned = true;
        };

        std::vector<Entry> mVec;
        std::vector<uint32_t> mFreeIndices;

        struct EmptyCache {};
        using CacheMap = std::conditional_t<std::is_pointer_v<T>, std::unordered_map<T, uint32_t>, EmptyCache>;
        CacheMap mBorrowedCache;

        static constexpr uint32_t INDEX_BITS = 20;
        static constexpr uint32_t INDEX_MASK = (1u << INDEX_BITS) - 1;
        static constexpr uint32_t GEN_MASK   = 0xFFFu; // 12 Bits (max. 4095)

        static uint32_t packId(uint32_t index, uint16_t gen) {
            return (static_cast<uint32_t>(gen) << INDEX_BITS) | (index & INDEX_MASK);
        }

        static uint32_t getIndex(uint32_t id) {
            return id & INDEX_MASK;
        }

        static uint16_t getGen(uint32_t id) {
            return static_cast<uint16_t>((id >> INDEX_BITS) & GEN_MASK);
        }


        uint32_t add(const T& item, bool owned = true) {
            if (!owned) {
                if constexpr (std::is_pointer_v<T>) {
                    auto it = mBorrowedCache.find(item);
                    if (it != mBorrowedCache.end()) {
                        uint32_t existingId = it->second;
                        uint32_t idx = getIndex(existingId);
                        if (idx > 0 && idx < mVec.size() && mVec[idx].isActive && mVec[idx].generation == getGen(existingId)) {
                            return existingId;
                        }
                    }
                }
            }

            if (mVec.empty()) {
                mVec.emplace_back();
            }

            uint32_t index = 0;
            if (!mFreeIndices.empty()) {
                index = mFreeIndices.back();
                mFreeIndices.pop_back();
            } else {
                index = static_cast<uint32_t>(mVec.size());
                mVec.emplace_back();
            }

            auto& slot = mVec[index];
            slot.data = item;
            slot.refCount = 0;
            slot.creationTime = Tools::time_since_start_milliseconds();
            slot.isActive = true;
            slot.isOwned = owned; // NEU

            uint32_t fullId = packId(index, slot.generation);

            if (!owned) {
                if constexpr (std::is_pointer_v<T>) {
                    mBorrowedCache[item] = fullId;
                }
            }

            return fullId;
        }

        // uint32_t add(const T& item) {
        //     if (mVec.empty()) {
        //         mVec.emplace_back();
        //     }
        //
        //     uint32_t index = 0;
        //     if (!mFreeIndices.empty()) {
        //         index = mFreeIndices.back();
        //         mFreeIndices.pop_back();
        //     } else {
        //         index = static_cast<uint32_t>(mVec.size());
        //         mVec.emplace_back();
        //     }
        //
        //     auto& slot = mVec[index];
        //     slot.data = item;
        //     slot.refCount = 0;
        //     slot.creationTime = Tools::time_since_start_milliseconds();
        //     slot.isActive = true;
        //
        //     return packId(index, slot.generation);
        // }

        auto get(uint32_t id) {
            uint32_t index = getIndex(id);
            uint16_t gen = getGen(id);

            if (index == 0 || index >= mVec.size() || !mVec[index].isActive || mVec[index].generation != gen) {
                if constexpr (std::is_pointer_v<T>) return static_cast<T>(nullptr);
                else return static_cast<T*>(nullptr);
            }

            if constexpr (std::is_pointer_v<T>) return mVec[index].data;
            else return &mVec[index].data;
        }

        void retain(uint32_t id) override {
            uint32_t index = getIndex(id);
            if (index == 0 || index >= mVec.size() || !mVec[index].isActive || mVec[index].generation != getGen(id)) return;
            mVec[index].refCount++;
        }

        void release(uint32_t id) override {
            uint32_t index = getIndex(id);
            if (index == 0 || index >= mVec.size() || !mVec[index].isActive || mVec[index].generation != getGen(id)) return;
            if (mVec[index].refCount > 0) mVec[index].refCount--;
        }

        void sweep(uint64_t curTime, uint64_t maxAgeMs) override {
            for (uint32_t index = 1; index < mVec.size(); ++index) {
                auto& slot = mVec[index];
                if (slot.isActive && slot.isOwned && slot.refCount < 1 && (curTime - slot.creationTime) > maxAgeMs) {
                    if constexpr (UnloadFunc != nullptr) {
                        UnloadFunc(slot.data);
                    }
                    slot.isActive = false;
                    slot.data = T{};

                    slot.generation = (slot.generation + 1) & GEN_MASK;
                    if (slot.generation == 0) slot.generation = 1;

                    mFreeIndices.push_back(index);
                }
            }
        }

        void clear() override {
            if constexpr (UnloadFunc != nullptr) {
                for (auto& slot : mVec) {
                    if (slot.isActive && slot.isOwned) {
                        UnloadFunc(slot.data);
                    }
                }
            }
            mVec.clear();
            mFreeIndices.clear();
            if constexpr (std::is_pointer_v<T>) {
                mBorrowedCache.clear();
            }
        }

        void printStats(const char* typeName, uint16_t typeId) const override {
            if (mVec.size() <= 1) return;

            size_t activeCount = 0;
            for (size_t i = 1; i < mVec.size(); ++i) {
                if (mVec[i].isActive) activeCount++;
            }

            Tools::printf("  [StructType: %s | TypeID: %u | Active: %zu | Slots: %zu]\n",
                          typeName, typeId, activeCount, mVec.size() - 1);

            for (uint32_t index = 1; index < mVec.size(); ++index) {
                const auto& entry = mVec[index];
                if (!entry.isActive) continue;

                const void* ptr = nullptr;
                if constexpr (std::is_pointer_v<T>) {
                    ptr = static_cast<const void*>(entry.data);
                } else {
                    ptr = static_cast<const void*>(&entry.data);
                }
                uint32_t fullId = packId(index, entry.generation);
                if (!entry.isOwned) {
                    Tools::printf("    -> Handle: %u (Idx: %u, Gen: %u) | Ptr: %p | Assigned: %d - Not owned by Storage\n",
                                  fullId, index, entry.generation, ptr, entry.refCount);
                } else {
                    Tools::printf("    -> Handle: %u (Idx: %u, Gen: %u) | Ptr: %p | Assigned: %d\n",
                              fullId, index, entry.generation, ptr, entry.refCount);
                }
            }
        }

        // --------------- Cloning -----------------------
        bool canClone() const override {
            return (UnloadFunc == nullptr && !std::is_pointer_v<T>);
        }

        uint32_t cloneFromPtr(const void* srcPtr) override {
            if constexpr (UnloadFunc != nullptr || std::is_pointer_v<T>) {
                return INVALID_ID;
            } else {
                if (!srcPtr) return INVALID_ID;
                T copy = *static_cast<const T*>(srcPtr);
                return add(copy);
            }
        }
        // --------------- Manual Destroy -----------------------
        bool destroy(uint32_t id) override{
            uint32_t index = getIndex(id);
            uint16_t gen = getGen(id);

            if (index == 0 || index >= mVec.size() || !mVec[index].isActive || mVec[index].generation != gen) {
                return false;
            }

            auto& slot = mVec[index];

            if (!slot.isOwned) {
                return false;
            }


            if constexpr (UnloadFunc != nullptr) {
                UnloadFunc(slot.data);
            }
            slot.isActive = false;
            slot.data = T{};
            slot.refCount = 0;

            slot.generation = (slot.generation + 1) & GEN_MASK;
            if (slot.generation == 0) slot.generation = 1;

            mFreeIndices.push_back(index);
            return true;
        }

        // --------------- Raw Access for subfields! -----------------------
        void* getRawPtr(uint32_t id) override {
            if constexpr (std::is_pointer_v<T>) {
                return static_cast<void*>(get(id));
            } else {
                return static_cast<void*>(get(id));
            }
        }

    }; // Class


}
