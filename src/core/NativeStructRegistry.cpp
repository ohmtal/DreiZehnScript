//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#include "NativeStructRegistry.h"

#include <cinttypes>
#include <string>
#include <unordered_map>
#include <functional>
#include "toolbox/ElfStorage.h"
#include "core/FunctionMap.h"

namespace DreiZehn {

    uint16_t NativeStructRegistry::allocateTypeId(const char* typeName, IElfStorage* storage) {
        static uint16_t nextTypeId = 1;
        uint16_t id = nextTypeId++;

        getStorages()[id] = storage;
        registerTypeName(id, typeName);

        std::string typeIdent = std::string("Type") + typeName;
        FunctionMap::RegisterConstants(typeIdent, id);

        return id;
    }

    void NativeStructRegistry::registerStorage(uint16_t typeId, IElfStorage* storage) {
        getStorages()[typeId] = storage;
    }

    void NativeStructRegistry::registerField(uint16_t typeId, uint32_t symbolId, StructFieldCallbacks&& cb) {
        auto& info = getTypeInfos()[typeId];
        info.typeId = typeId;
        info.fields[symbolId] = std::move(cb);
    }

    void NativeStructRegistry::registerTypeName(uint16_t typeId, const char* name) {
        auto& info = getTypeInfos()[typeId];
        info.typeId = typeId;
        info.name = name;
    }


    void NativeStructRegistry::printAllStats() {
        auto& storages = getStorages();
        Tools::printf("=== Native Structs / Handles (%zu Types registered) ===\n", storages.size());

        for (const auto& [typeId, storage] : storages) {
            if (storage) {
                storage->printStats(getTypeName(typeId), typeId);
            }
        }
    }

}
