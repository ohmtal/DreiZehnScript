//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#include "NativeStructRegistry.h"

#include <cinttypes>
#include <string>
#include <unordered_map>
#include <functional>
#include "core/FunctionMap.h"
#include "NativeStructStorage.h"

namespace DreiZehn {

    std::vector<StructFieldCallbacks>& NativeStructRegistry::getFlatCallbacks() {
        static std::vector<StructFieldCallbacks> flat;
        return flat;
    }

    uint16_t NativeStructRegistry::allocateTypeId(const char* typeName, INativeStructStorage* storage) {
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

    ValueVector NativeStructRegistry::structToValueVector( const Value& self) {
        uint16_t typeId = self.getNativeStructTypeId();
        auto& infos = getTypeInfos();
        const auto& info = infos[typeId];
        const auto& flat = getFlatCallbacks();
        ValueVector result;
        for (const auto& entry : info.fields) {
            const auto& cb = flat[entry.flatIndex];
            if (!cb.get) continue;
            Value fieldVal;
            if (cb.get(self, cb.offset, fieldVal)) {
                result.push_back(fieldVal);
            }
        }
        return result;
    }

    std::string NativeStructRegistry::structToString(uint16_t typeId, const Value& self) {
        typeId &= StructViewTable::TYPE_MASK;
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


     // -------------- cloning -----------------------------
     bool NativeStructRegistry::canClone(const Value& v) {
         uint16_t typeId = v.getNativeStructTypeId();
         auto& storages = getStorages();

         if (typeId > 0 && typeId < storages.size() && storages[typeId]) {
             return storages[typeId]->canClone();
         }
         return false;
     }



     Value NativeStructRegistry::clone(const Value& v) {
         uint16_t typeId = v.getNativeStructTypeId();
         auto& storages = getStorages();

         if (typeId > 0 && typeId < storages.size() && storages[typeId]) {
             void* rawPtr = resolveNativeStructPtr(v);
             uint32_t newId = storages[typeId]->cloneFromPtr(rawPtr);
             if (newId != INVALID_ID) {
                 return Value(typeId, newId); // erzeugt eine echte, eigenständige Kopie!
             }
         }
         return NaNValue;
     }

    // Value NativeStructRegistry::clone(const Value& v) {
    //     uint16_t typeId = v.getNativeStructTypeId();
    //     auto& storages = getStorages();
    //
    //     if (typeId > 0 && typeId < storages.size() && storages[typeId]) {
    //         uint32_t newId = storages[typeId]->clone(v.getNativeStructInstanceId());
    //         if (newId != INVALID_ID) {
    //             return Value(typeId, newId);
    //         }
    //     }
    //     return NaNValue;
    // }

    // --------------- ptr for subfields and non copy ---------------
    void* resolveNativeStructPtr(const Value& v) {
        uint16_t rawTypeId  = v.getNativeStructTypeId();
        uint32_t instanceId = v.getNativeStructInstanceId();

        if ((rawTypeId & StructViewTable::VIEW_FLAG) == 0) {
            auto* storage = NativeStructRegistry::findStorage(rawTypeId);
            return storage ? storage->getRawPtr(instanceId) : nullptr;
        } else {
            const StructViewEntry* view = StructViewTable::get(instanceId);
            if (!view) return nullptr;

            auto* parentStorage = NativeStructRegistry::findStorage(view->parentStorageTypeId);
            if (!parentStorage) return nullptr;

            void* basePtr = parentStorage->getRawPtr(view->parentInstanceId);
            return basePtr ? (static_cast<uint8_t*>(basePtr) + view->byteOffset) : nullptr;
        }
    }


}
