//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#include <cinttypes>
#include "core/Value.h"
#include "NativeStructRegistry.h"

namespace DreiZehn {



    Value NativeStructField_getSlowPath(uint16_t typeId, const Value& struct_value, U32 symId, NativeStructField_Cache& cache)
    {
        uint16_t flatIdx = NativeStructRegistry::findFieldFlatIndex(typeId, symId);
        if (flatIdx == UINT16_MAX) [[unlikely]] {
            Tools::errorf("Load Struct Field::Unknown Field: %s[%u] in struct: %s\n",
                          SymbolTable::getName(symId).c_str(), symId,
                          NativeStructRegistry::getTypeName(typeId));
            return NaNValue;
        }

        cache.typeId = typeId;
        cache.flatIndex = flatIdx;

        Value result = NaNValue;
        const auto& fieldCb = NativeStructRegistry::getFlatCallbackUnchecked(flatIdx);
        if (!fieldCb.get || !fieldCb.get(struct_value, fieldCb.offset, result)) [[unlikely]] {
            Tools::errorf("Load Struct Field::Getter failed for %s[%u] in struct: %s\n",
                          SymbolTable::getName(symId).c_str(), symId,
                          NativeStructRegistry::getTypeName(typeId));
        }
        return result;
    }

    bool NativeStructField_setSlowPath(uint16_t typeId, const Value& struct_value
    , U32 symId, const Value& value, NativeStructField_Cache& cache)
    {
        uint16_t flatIdx = NativeStructRegistry::findFieldFlatIndex(typeId, symId);
        if (flatIdx == UINT16_MAX) [[unlikely]] {
            Tools::errorf("Save Struct Field::Unknown Field: %s[%u] in struct: %s\n",
                          SymbolTable::getName(symId).c_str(), symId,
                          NativeStructRegistry::getTypeName(typeId));
            return false;
        }

        cache.typeId = typeId;
        cache.flatIndex = flatIdx;

        const auto& fieldCb = NativeStructRegistry::getFlatCallbackUnchecked(flatIdx);
        if (!fieldCb.set || !fieldCb.set(struct_value, fieldCb.offset, value)) [[unlikely]] {
            Tools::errorf("Save Struct Field::Setter failed for %s[%u] in struct: %s (value: %s)\n",
                          SymbolTable::getName(symId).c_str(), symId,
                          NativeStructRegistry::getTypeName(typeId), value.toString().c_str());
            return false;
        }
        return true;
    }


    const std::string NativeStructField_toString(const Value& struct_value) {
        if (struct_value.isAnyNativeStruct()) {
            uint16_t typeId = struct_value.getNativeStructTypeId();
            return NativeStructRegistry::structToString(typeId, struct_value).c_str();
        } else {
            return "Not a Struct";
        }
    }



} //namespace

