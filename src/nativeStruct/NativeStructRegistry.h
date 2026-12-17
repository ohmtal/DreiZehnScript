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

        uint16_t flatIdx = infos[typeId].fields[index].flatIndex;
        return &getFlatCallbacks()[flatIdx];
    }

    static const StructFieldCallbacks* findField(uint16_t typeId, uint32_t symbolId) {
        size_t index = findFieldIndex(typeId, symbolId);
        return (index != SIZE_MAX) ? getFieldByIndex(typeId, index) : nullptr;
    }

    static uint16_t findFieldFlatIndex(uint16_t typeId, uint32_t symbolId) {
        auto& infos = getTypeInfos();
        if (typeId >= infos.size()) return UINT16_MAX;

        const auto& info = infos[typeId];
        auto it = info.fieldLookup.find(symbolId);
        if (it == info.fieldLookup.end()) return UINT16_MAX;

        return info.fields[it->second].flatIndex;
    }

    // static inline const StructFieldCallbacks& getFlatCallbackUnchecked(uint16_t flatIndex) {
        // return getFlatCallbacks()[flatIndex];
    // }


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

    static bool canClone(const Value& v);
    static Value clone(const Value& v);

private:

    static INativeStructStorage* findStorage(uint16_t typeId) {
        auto& map = getStorages();
        if (typeId >= map.size()) return nullptr;
        return map[typeId];
    }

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


} // namespace DreiZehn
