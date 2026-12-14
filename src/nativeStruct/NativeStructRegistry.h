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
    using GetFn = std::function<bool(const Value& self, Value& outRet)>;
    using SetFn = std::function<bool(const Value& self, const Value& newVal)>;

    GetFn get;
    SetFn set;
};

struct StructTypeInfo {
    uint16_t typeId;
    const char* name;
    std::unordered_map<uint32_t, StructFieldCallbacks> fields;
};

inline bool NativeStructRegistry_shutdown_clean_done = false;

class NativeStructRegistry {
public:
    static uint16_t allocateTypeId(const char* typeName, IElfStorage* storage);
    static void registerField(uint16_t typeId, uint32_t symbolId, StructFieldCallbacks&& cb);
    static void registerTypeName(uint16_t requestedTypeId, const char* name);
    static void setTypeName(uint16_t typeId, const char* name);

    static void printAllStats();

    static const char* getTypeName(uint16_t typeId) {
        auto& infos = getTypeInfos();
        if (typeId >= infos.size()) return "UnknownStruct";
        return infos[typeId].name;
    }

    static const StructFieldCallbacks* findField(uint16_t typeId, uint32_t symbolId) {
        auto& infos = getTypeInfos();
        if (typeId >= infos.size()) return nullptr;

        auto& fields = infos[typeId].fields;
        auto fieldIt = fields.find(symbolId);
        return (fieldIt != fields.end()) ? &fieldIt->second : nullptr;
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
