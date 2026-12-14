//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#pragma once

#include <cinttypes>
#include <string>
#include <functional>
#include <unordered_map>
#include "toolbox/ElfStorage.h"

namespace DreiZehn {

// -----------------------------------------------------------------------------
// Getter setter
// -----------------------------------------------------------------------------
class Value; //FWD

struct StructFieldCallbacks {
    using GetFn = bool(*)(const Value& self, uint32_t offset, Value& outRet);
    using SetFn = bool(*)(const Value& self, uint32_t offset, const Value& newVal);

    GetFn get = nullptr;
    SetFn set = nullptr;
    uint32_t offset = 0;
};


// // struct StructTypeInfo {
// //     uint16_t typeId;
// //     const char* name;
// //     std::unordered_map<uint32_t, StructFieldCallbacks> fields;
// // };

struct StructFieldEntry {
    uint32_t symbolId;              // 4 Bytes
    // 4 Bytes Padding
    const char* name;               // 8 Bytes
    StructFieldCallbacks callbacks; // 24 Bytes
};
// struct StructFieldEntry {
//     uint32_t symbolId;
//     const char* name;
//     StructFieldCallbacks callbacks;
// };

struct StructTypeInfo {
    uint16_t typeId;
    const char* name;

    std::vector<StructFieldEntry> fields;
    std::unordered_map<uint32_t, size_t> fieldLookup;

};


inline bool NativeStructRegistry_shutdown_clean_done = false;

class NativeStructRegistry {
public:
    static uint16_t allocateTypeId(const char* typeName, IElfStorage* storage);
    static void registerField(uint16_t typeId, uint32_t symbolId, const char* name, StructFieldCallbacks cb);

    static void registerTypeName(uint16_t requestedTypeId, const char* name);
    static void setTypeName(uint16_t typeId, const char* name);

    static void printAllStats();
    static std::string structToString(uint16_t typeId, const Value& self) ;

    static const char* getTypeName(uint16_t typeId) {
        auto& infos = getTypeInfos();
        if (typeId >= infos.size()) return "UnknownStruct";
        return infos[typeId].name;
    }

    // return the field index for caching
    static size_t findFieldIndex(uint16_t typeId, uint32_t symbolId) {
        auto& infos = getTypeInfos();
        if (typeId >= infos.size()) return SIZE_MAX;

        const auto& lookup = infos[typeId].fieldLookup;
        auto it = lookup.find(symbolId);
        return (it != lookup.end()) ? it->second : SIZE_MAX;
    }

    static const StructFieldCallbacks* getFieldByIndex(uint16_t typeId, size_t index) {
        auto& infos = getTypeInfos();
        if (typeId >= infos.size() || index >= infos[typeId].fields.size()) return nullptr;
        return &infos[typeId].fields[index].callbacks;
    }

    static const StructFieldCallbacks* findField(uint16_t typeId, uint32_t symbolId) {
        size_t index = findFieldIndex(typeId, symbolId);
        return (index != SIZE_MAX) ? getFieldByIndex(typeId, index) : nullptr;
    }

    static inline const StructFieldCallbacks& getFieldUnchecked(uint16_t typeId, uint16_t index) {
        return getTypeInfos()[typeId].fields[index].callbacks;
    }

    // // static const StructFieldCallbacks* findField(uint16_t typeId, uint32_t symbolId) {
    // //     auto& infos = getTypeInfos();
    // //     if (typeId >= infos.size()) return nullptr;
    // //
    // //     auto& fields = infos[typeId].fields;
    // //     auto fieldIt = fields.find(symbolId);
    // //     return (fieldIt != fields.end()) ? &fieldIt->second : nullptr;
    // // }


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

    static void clearAll(bool isShutDown) {
        if (NativeStructRegistry_shutdown_clean_done) return;
        for (auto& storage : getStorages()) {
            if (storage) {
                storage->clear();
            }
        }
        if (isShutDown) NativeStructRegistry_shutdown_clean_done = true;
    }

    //  void sweep(uint64_t curTime, uint64_t maxAgeMs)
    static void sweepAll(uint64_t curTime, uint64_t maxAgeMs) {
        for (auto& storage : getStorages()) {
            if (storage) {
                storage->sweep(curTime, maxAgeMs);
            }
        }
    }


private:

    static IElfStorage* findStorage(uint16_t typeId) {
        auto& map = getStorages();
        if (typeId >= map.size()) return nullptr;
        return map[typeId];
    }

    static std::vector<IElfStorage*>& getStorages() {
        static std::vector<IElfStorage*> storages;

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


} // namespace DreiZehn
