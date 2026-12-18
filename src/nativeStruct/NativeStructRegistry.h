//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#pragma once

#include <cinttypes>
#include <string>
#include <functional>
#include <unordered_map>
#include "NativeStructStorage.h"

namespace DreiZehn {

// -----------------------------------------------------------------------------
// Getter setter
// -----------------------------------------------------------------------------
class Value; //FWD

struct StructFieldCallbacks {
    using GetFn = bool(*)(const Value& self, uint32_t offset, Value& outRet);
    using SetFn = bool(*)(const Value& self, uint32_t offset, const Value& newVal);

    GetFn get = nullptr;    // 8
    SetFn set = nullptr;    // 16
    uint32_t offset = 0;    // 20
    uint32_t _pad[3] = {};  // 32
};


struct StructFieldEntry {
    uint32_t symbolId;
    uint16_t flatIndex;
    const char* name;
};

struct StructTypeInfo {
    uint16_t typeId;
    const char* name;

    std::vector<StructFieldEntry> fields;
    std::unordered_map<uint32_t, size_t> fieldLookup;

};

// ---------------- subfields >>>>>
struct StructViewEntry {
    uint16_t parentStorageTypeId = 0;
    uint32_t parentInstanceId = 0;
    uint32_t byteOffset = 0;
    int32_t  refCount = 0;
    uint16_t generation = 1;
    uint64_t creationTime = 0;
    bool     isActive = false;
};
class StructViewTable {
public:
    static constexpr uint16_t VIEW_FLAG = 0x8000;
    static constexpr uint16_t TYPE_MASK = 0x7FFF;

    static constexpr uint32_t INDEX_BITS = 20;
    static constexpr uint32_t INDEX_MASK = (1u << INDEX_BITS) - 1;
    static constexpr uint32_t GEN_MASK   = 0xFFFu;

    // Nur deklarieren, noch nicht auf NativeStructRegistry zugreifen:
    static uint32_t create(uint16_t parentStorageTypeId, uint32_t parentInstanceId, uint32_t byteOffset);
    static void release(uint32_t viewId);
    static void sweep(uint64_t curTime, uint64_t maxAgeMs);

    static const StructViewEntry* get(uint32_t viewId) {
        auto& vec = getVec();
        uint32_t idx = viewId & INDEX_MASK;
        uint16_t gen = static_cast<uint16_t>((viewId >> INDEX_BITS) & GEN_MASK);
        if (idx == 0 || idx >= vec.size() || !vec[idx].isActive || vec[idx].generation != gen) {
            return nullptr;
        }
        return &vec[idx];
    }

    static void retain(uint32_t viewId) {
        auto& vec = getVec();
        uint32_t idx = viewId & INDEX_MASK;
        uint16_t gen = static_cast<uint16_t>((viewId >> INDEX_BITS) & GEN_MASK);
        if (idx == 0 || idx >= vec.size() || !vec[idx].isActive || vec[idx].generation != gen) return;
        vec[idx].refCount++;
    }

    static void clear() {
        getVec().clear();
        getFreeList().clear();
    }

private:
    static std::vector<StructViewEntry>& getVec() { static std::vector<StructViewEntry> v; return v; }
    static std::vector<uint32_t>& getFreeList()   { static std::vector<uint32_t> f; return f; }
};


// <<<<<<<<<<<< subfields


inline bool NativeStructRegistry_shutdown_clean_done = false;

class NativeStructRegistry {
public:


    static std::vector<StructFieldCallbacks>& getFlatCallbacks();
    static inline const StructFieldCallbacks& getFlatCallbackUnchecked(uint16_t flatIndex) {
        return getFlatCallbacks()[flatIndex];
    }

    static uint16_t allocateTypeId(const char* typeName, INativeStructStorage* storage);
    static void registerField(uint16_t typeId, uint32_t symbolId, const char* name, StructFieldCallbacks cb);

    static void registerTypeName(uint16_t requestedTypeId, const char* name);
    static void setTypeName(uint16_t typeId, const char* name);

    static void printAllStats();
    static std::string structToString(uint16_t typeId, const Value& self) ;
    static ValueVector structToValueVector( const Value& self ) ;

    static const char* getTypeName(uint16_t typeId) {
        typeId &= StructViewTable::TYPE_MASK; // <-- NEU
        auto& infos = getTypeInfos();
        if (typeId >= infos.size()) return "UnknownStruct";
        return infos[typeId].name;
    }

    static size_t findFieldIndex(uint16_t typeId, uint32_t symbolId) {
        typeId &= StructViewTable::TYPE_MASK; // <-- NEU
        auto& infos = getTypeInfos();
        if (typeId >= infos.size()) return SIZE_MAX;

        const auto& lookup = infos[typeId].fieldLookup;
        auto it = lookup.find(symbolId);
        return (it != lookup.end()) ? it->second : SIZE_MAX;
    }

    static const StructFieldCallbacks* getFieldByIndex(uint16_t typeId, size_t index) {
        typeId &= StructViewTable::TYPE_MASK; // <-- NEU
        auto& infos = getTypeInfos();
        if (typeId >= infos.size() || index >= infos[typeId].fields.size()) return nullptr;

        uint16_t flatIdx = infos[typeId].fields[index].flatIndex;
        return &getFlatCallbacks()[flatIdx];
    }

    static uint16_t findFieldFlatIndex(uint16_t typeId, uint32_t symbolId) {
        typeId &= StructViewTable::TYPE_MASK; // <-- NEU
        auto& infos = getTypeInfos();
        if (typeId >= infos.size()) return UINT16_MAX;

        const auto& info = infos[typeId];
        auto it = info.fieldLookup.find(symbolId);
        if (it == info.fieldLookup.end()) return UINT16_MAX;

        return info.fields[it->second].flatIndex;
    }

    // static const char* getTypeName(uint16_t typeId) {
    //     auto& infos = getTypeInfos();
    //     if (typeId >= infos.size()) return "UnknownStruct";
    //     return infos[typeId].name;
    // }
    //
    // // return the field index for caching
    // static size_t findFieldIndex(uint16_t typeId, uint32_t symbolId) {
    //     auto& infos = getTypeInfos();
    //     if (typeId >= infos.size()) return SIZE_MAX;
    //
    //     const auto& lookup = infos[typeId].fieldLookup;
    //     auto it = lookup.find(symbolId);
    //     return (it != lookup.end()) ? it->second : SIZE_MAX;
    // }
    //
    // static const StructFieldCallbacks* getFieldByIndex(uint16_t typeId, size_t index) {
    //     auto& infos = getTypeInfos();
    //     if (typeId >= infos.size() || index >= infos[typeId].fields.size()) return nullptr;
    //
    //     uint16_t flatIdx = infos[typeId].fields[index].flatIndex;
    //     return &getFlatCallbacks()[flatIdx];
    // }
    //
    //
    // static uint16_t findFieldFlatIndex(uint16_t typeId, uint32_t symbolId) {
    //     auto& infos = getTypeInfos();
    //     if (typeId >= infos.size()) return UINT16_MAX;
    //
    //     const auto& info = infos[typeId];
    //     auto it = info.fieldLookup.find(symbolId);
    //     if (it == info.fieldLookup.end()) return UINT16_MAX;
    //
    //     return info.fields[it->second].flatIndex;
    // }

    static const StructFieldCallbacks* findField(uint16_t typeId, uint32_t symbolId) {
        size_t index = findFieldIndex(typeId, symbolId);
        return (index != SIZE_MAX) ? getFieldByIndex(typeId, index) : nullptr;
    }

    static void retainValue(uint64_t packedPayload) {
        uint16_t rawTypeId = static_cast<uint16_t>(packedPayload >> 32);
        uint32_t id        = static_cast<uint32_t>(packedPayload);

        if (rawTypeId & StructViewTable::VIEW_FLAG) {
            StructViewTable::retain(id);
        } else if (auto* storage = findStorage(rawTypeId)) {
            storage->retain(id);
        }
    }

    static void releaseValue(uint64_t packedPayload) {
        uint16_t rawTypeId = static_cast<uint16_t>(packedPayload >> 32);
        uint32_t id        = static_cast<uint32_t>(packedPayload);

        if (rawTypeId & StructViewTable::VIEW_FLAG) {
            StructViewTable::release(id);
        } else if (auto* storage = findStorage(rawTypeId)) {
            storage->release(id);
        }
    }

    static void clearAll(bool isShutDown) {
        if (NativeStructRegistry_shutdown_clean_done) return;
        StructViewTable::clear(); // <-- Views zuerst leeren
        for (auto& storage : getStorages()) {
            if (storage) {
                storage->clear();
            }
        }
        if (isShutDown) NativeStructRegistry_shutdown_clean_done = true;
    }

    static void sweepAll(uint64_t curTime, uint64_t maxAgeMs) {
        StructViewTable::sweep(curTime, maxAgeMs); // <-- Ungenutzte Views zuerst aufräumen (gibt Parents frei!)
        for (auto& storage : getStorages()) {
            if (storage) {
                storage->sweep(curTime, maxAgeMs);
            }
        }
    }

    static bool canClone(const Value& v);
    static Value clone(const Value& v);

    static INativeStructStorage* findStorage(uint16_t typeId) {
        typeId &= StructViewTable::TYPE_MASK; // <-- View-Flag
        auto& map = getStorages();
        if (typeId >= map.size()) return nullptr;
        return map[typeId];
    }
private:

    // static INativeStructStorage* findStorage(uint16_t typeId) {
    //     auto& map = getStorages();
    //     if (typeId >= map.size()) return nullptr;
    //     return map[typeId];
    // }

    static std::vector<INativeStructStorage*>& getStorages() {
        static std::vector<INativeStructStorage*> storages;

        // NOTE or on shutdown !
        struct CleanupGuard {
            ~CleanupGuard() { NativeStructRegistry::clearAll(true); }
        };
        static CleanupGuard guard;
        return storages;
    }

    static std::vector<StructTypeInfo>& getTypeInfos() {
        static std::vector<StructTypeInfo> typeInfos;
        return typeInfos;
    }

};
// -----------------------------------------------------------------------------
// ---- SubFields ----

inline uint32_t StructViewTable::create(uint16_t parentStorageTypeId, uint32_t parentInstanceId, uint32_t byteOffset) {
    auto& vec = getVec();
    auto& freeList = getFreeList();
    if (vec.empty()) vec.emplace_back();

    uint32_t idx = 0;
    if (!freeList.empty()) {
        idx = freeList.back();
        freeList.pop_back();
    } else {
        idx = static_cast<uint32_t>(vec.size());
        vec.emplace_back();
    }

    auto& slot = vec[idx];
    slot.parentStorageTypeId = parentStorageTypeId;
    slot.parentInstanceId    = parentInstanceId;
    slot.byteOffset          = byteOffset;
    slot.refCount            = 0;
    slot.creationTime        = Tools::time_since_start_milliseconds();
    slot.isActive            = true;

    if (auto* parentStorage = NativeStructRegistry::findStorage(parentStorageTypeId)) {
        parentStorage->retain(parentInstanceId);
    }

    return (static_cast<uint32_t>(slot.generation) << INDEX_BITS) | (idx & INDEX_MASK);
}

inline void StructViewTable::release(uint32_t viewId) {
    auto& vec = getVec();
    uint32_t idx = viewId & INDEX_MASK;
    uint16_t gen = static_cast<uint16_t>((viewId >> INDEX_BITS) & GEN_MASK);
    if (idx == 0 || idx >= vec.size() || !vec[idx].isActive || vec[idx].generation != gen) return;

    auto& slot = vec[idx];
    if (slot.refCount > 0) slot.refCount--;

    if (slot.refCount == 0) {
        if (auto* parentStorage = NativeStructRegistry::findStorage(slot.parentStorageTypeId)) {
            parentStorage->release(slot.parentInstanceId);
        }
        slot.isActive = false;
        slot.generation = (slot.generation + 1) & GEN_MASK;
        if (slot.generation == 0) slot.generation = 1;
        getFreeList().push_back(idx);
    }
}

inline void StructViewTable::sweep(uint64_t curTime, uint64_t maxAgeMs) {
    auto& vec = getVec();
    auto& freeList = getFreeList();
    for (uint32_t idx = 1; idx < vec.size(); ++idx) {
        auto& slot = vec[idx];
        if (slot.isActive && slot.refCount < 1 && (curTime - slot.creationTime) > maxAgeMs) {
            if (auto* parentStorage = NativeStructRegistry::findStorage(slot.parentStorageTypeId)) {
                parentStorage->release(slot.parentInstanceId);
            }
            slot.isActive = false;
            slot.generation = (slot.generation + 1) & GEN_MASK;
            if (slot.generation == 0) slot.generation = 1;
            freeList.push_back(idx);
        }
    }
}

void* resolveNativeStructPtr(const Value& v);


} // namespace DreiZehn
