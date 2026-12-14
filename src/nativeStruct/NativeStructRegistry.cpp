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

    std::vector<StructFieldCallbacks>& NativeStructRegistry::getFlatCallbacks() {
        static std::vector<StructFieldCallbacks> flat;
        return flat;
    }

    uint16_t NativeStructRegistry::allocateTypeId(const char* typeName, IElfStorage* storage) {
        if (getStorages().size() == 0) getStorages().push_back({}); // 0 is reserved
        uint16_t id = getStorages().size();
        getStorages().push_back(storage);
        registerTypeName(id,typeName);
        std::string typeIdent = std::string("Type") + typeName;
        FunctionMap::RegisterConstants(typeIdent, id);

        return id;
    }

    void NativeStructRegistry::registerField(uint16_t typeId, uint32_t symbolId, const char* name, StructFieldCallbacks cb) {
        assert(typeId < getTypeInfos().size() && "TypeInfo overflow!");
        auto& info = getTypeInfos()[typeId];
        info.typeId = typeId;

        auto& flat = getFlatCallbacks();
        auto it = info.fieldLookup.find(symbolId);
        if (it != info.fieldLookup.end()) {
            auto& entry = info.fields[it->second];
            entry.name = name;
            flat[entry.flatIndex] = cb; // flat!
        } else {
            assert(flat.size() < UINT16_MAX && "Flat callback limit reached!");
            uint16_t flatIdx = static_cast<uint16_t>(flat.size());
            flat.push_back(cb);

            size_t localIdx = info.fields.size();
            info.fields.push_back(StructFieldEntry{
                .symbolId = symbolId,
                .flatIndex = flatIdx,
                .name = name
            });
            info.fieldLookup[symbolId] = localIdx;
        }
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

    void NativeStructRegistry::printAllStats() {
        auto& storages = getStorages();
        Tools::printf("=== Native Structs / Handles (%zu Types registered) ===\n", storages.size());
        U16 typeId = 0;
        for (const auto& storage : storages) {
            if (storage) {
                storage->printStats(getTypeName(typeId), typeId);
            }
            typeId++;
        }
    }

    std::string NativeStructRegistry::structToString(uint16_t typeId, const Value& self) {
        auto& infos = getTypeInfos();
        if (typeId >= infos.size()) return "<UnknownStruct>";

        const auto& info = infos[typeId];
        const auto& flat = getFlatCallbacks();
        std::string result = std::string(info.name ? info.name : "Struct") + " { ";

        bool first = true;
        for (const auto& entry : info.fields) {
            const auto& cb = flat[entry.flatIndex];
            if (!cb.get) continue;

            if (!first) result += ", ";
            first = false;

            result += (entry.name ? entry.name : "<unnamed>");
            result += ": ";

            Value fieldVal;
            if (cb.get(self, cb.offset, fieldVal)) {
                result += fieldVal.toString();
            } else {
                result += "<error>";
            }
        }

        result += " }";
        return result;
    }



}
