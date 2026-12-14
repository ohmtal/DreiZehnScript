#pragma once

#include "core/Value.h"

namespace DreiZehn {


    const std::string NativeStructField_toString(const Value& struct_value);

    // -------------------------------------------------------------------------
    // moved to Types
    // -------------------------------------------------------------------------
    // // struct NativeStructField_Cache {
    // //     uint16_t typeId = UINT16_MAX;
    // //     uint16_t fieldIndex = UINT16_MAX;
    // // };

    // -------------------------------------------------------------------------
    // Getter
    // -------------------------------------------------------------------------
    Value NativeStructField_getSlowPath(uint16_t typeId, const Value& struct_value, U32 symId, NativeStructField_Cache& cache);
    inline Value NativeStructField_get(const Value& struct_value, U32 symId, NativeStructField_Cache& cache) {
        if (!struct_value.isAnyNativeStruct()) [[unlikely]] {
            Tools::errorf("Value is not a Struct! %s\n", struct_value.toString().c_str());
            return NaNValue;
        }

        uint16_t typeId = struct_value.getNativeStructTypeId();

        if (typeId == cache.typeId && cache.flatIndex != UINT16_MAX) [[likely]] {
            Value result = NaNValue;
            const auto& fieldCb = NativeStructRegistry::getFlatCallbackUnchecked(cache.flatIndex);
            if (fieldCb.get && fieldCb.get(struct_value, fieldCb.offset, result)) [[likely]] {
                return result;
            }
        }

        return NativeStructField_getSlowPath(typeId,struct_value,symId,cache);

        // uint16_t flatIdx = NativeStructRegistry::findFieldFlatIndex(typeId, symId);
        // if (flatIdx == UINT16_MAX) [[unlikely]] {
        //     Tools::errorf("Load Struct Field::Unknown Field: %s[%u] in struct: %s\n",
        //                   SymbolTable::getName(symId).c_str(), symId,
        //                   NativeStructRegistry::getTypeName(typeId));
        //     return NaNValue;
        // }
        //
        // cache.typeId = typeId;
        // cache.flatIndex = flatIdx;
        //
        // Value result = NaNValue;
        // const auto& fieldCb = NativeStructRegistry::getFlatCallbackUnchecked(flatIdx);
        // if (!fieldCb.get || !fieldCb.get(struct_value, fieldCb.offset, result)) [[unlikely]] {
        //     Tools::errorf("Load Struct Field::Getter failed for %s[%u] in struct: %s\n",
        //                   SymbolTable::getName(symId).c_str(), symId,
        //                   NativeStructRegistry::getTypeName(typeId));
        // }
        // return result;
    }
    // -------------------------------------------------------------------------
    // Setter
    // -------------------------------------------------------------------------
    bool NativeStructField_setSlowPath(uint16_t typeId, const Value& struct_value
        , U32 symId, const Value& value, NativeStructField_Cache& cache);

    inline bool NativeStructField_set(const Value& struct_value, U32 symId
            , const Value& value, NativeStructField_Cache& cache)
    {
        if (!struct_value.isAnyNativeStruct()) [[unlikely]] {
            Tools::errorf("Value is not a Struct! %s\n", struct_value.toString().c_str());
            return false;
        }

        uint16_t typeId = struct_value.getNativeStructTypeId();

        if (typeId == cache.typeId && cache.flatIndex != UINT16_MAX) [[likely]] {
            const auto& fieldCb = NativeStructRegistry::getFlatCallbackUnchecked(cache.flatIndex);
            if (fieldCb.set && fieldCb.set(struct_value, fieldCb.offset, value)) [[likely]] {
                return true;
            }
        }

        return NativeStructField_setSlowPath(typeId, struct_value , symId, value, cache);

        // uint16_t flatIdx = NativeStructRegistry::findFieldFlatIndex(typeId, symId);
        // if (flatIdx == UINT16_MAX) [[unlikely]] {
        //     Tools::errorf("Save Struct Field::Unknown Field: %s[%u] in struct: %s\n",
        //                   SymbolTable::getName(symId).c_str(), symId,
        //                   NativeStructRegistry::getTypeName(typeId));
        //     return false;
        // }
        //
        // cache.typeId = typeId;
        // cache.flatIndex = flatIdx;
        //
        // const auto& fieldCb = NativeStructRegistry::getFlatCallbackUnchecked(flatIdx);
        // if (!fieldCb.set || !fieldCb.set(struct_value, fieldCb.offset, value)) [[unlikely]] {
        //     Tools::errorf("Save Struct Field::Setter failed for %s[%u] in struct: %s (value: %s)\n",
        //                   SymbolTable::getName(symId).c_str(), symId,
        //                   NativeStructRegistry::getTypeName(typeId), value.toString().c_str());
        //     return false;
        // }
        // return true;
    }
    // -------------------------------------------------------------------------

}

