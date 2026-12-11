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
        if (getStorages().size() == 0) getStorages().push_back({}); // 0 is reserved
        uint16_t id = getStorages().size();
        getStorages().push_back(storage);
        registerTypeName(id,typeName);
        std::string typeIdent = std::string("Type") + typeName;
        FunctionMap::RegisterConstants(typeIdent, id);

        return id;
    }


//     uint16_t NativeStructRegistry::allocateTypeId(const char* typeName, IElfStorage* storage) {
//
//         static uint16_t nextTypeId = 1;
//         uint16_t id = nextTypeId++;
//
//         getStorages()[id] = storage;
//         registerTypeName(id, typeName);
//
//         std::string typeIdent = std::string("Type") + typeName;
//         FunctionMap::RegisterConstants(typeIdent, id);
//
//         return id;
//     }

    // // void NativeStructRegistry::registerStorage(uint16_t typeId, IElfStorage* storage) {
    // //     getStorages()[typeId] = storage;
    // // }

    void NativeStructRegistry::registerField(uint16_t typeId, uint32_t symbolId, StructFieldCallbacks&& cb) {
        assert(typeId < getTypeInfos().size() && "TypeInfo overflow!");
        auto& info = getTypeInfos()[typeId];
        info.typeId = typeId;
        info.fields[symbolId] = std::move(cb);
    }

    void NativeStructRegistry::setTypeName( uint16_t typeId, const char* name) {
        assert( typeId < getTypeInfos().size() && "setTypeName out of bounds ");
        getTypeInfos()[typeId].name = name;
    }
    void NativeStructRegistry::registerTypeName( uint16_t requestedTypeId, const char* name) {
        if (getTypeInfos().size() == 0) getTypeInfos().push_back({});
        uint16_t typeId = getTypeInfos().size();
        assert( typeId == requestedTypeId && "registerTypeName id missmatch");
        getTypeInfos().push_back({typeId,name});
    }
    // void NativeStructRegistry::registerTypeName(uint16_t typeId, const char* name) {
    //     auto& info = getTypeInfos()[typeId];
    //     info.typeId = typeId;
    //     info.name = name;
    // }

    void NativeStructRegistry::printAllStats() {
        auto& storages = getStorages();
        Tools::printf("=== Native Structs / Handles (%zu Types registered) ===\n", storages.size());
        U16 typeId;
        for (const auto& storage : storages) {
            if (storage) {
                storage->printStats(getTypeName(typeId), typeId);
            }
        }
    }

    // void NativeStructRegistry::printAllStats() {
    //     auto& storages = getStorages();
    //     Tools::printf("=== Native Structs / Handles (%zu Types registered) ===\n", storages.size());
    //
    //     for (const auto& [typeId, storage] : storages) {
    //         if (storage) {
    //             storage->printStats(getTypeName(typeId), typeId);
    //         }
    //     }
    // }

}
