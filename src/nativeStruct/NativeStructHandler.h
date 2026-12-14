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


    inline Value NativeStructField_getCached(const Value& struct_value, uint16_t typeId, size_t fieldIndex) {
        Value result = NaNValue;
        const auto* fieldCb = NativeStructRegistry::getFieldByIndex(typeId,fieldIndex);

        if (!fieldCb || !fieldCb->get || !fieldCb->get(struct_value,fieldCb->offset, result)) [[unlikely]] {
            Tools::errorf("Load Struct Field (Cached)::Invalid field index [%zu] in struct: %s\n",
                          fieldIndex, NativeStructRegistry::getTypeName(typeId));
        }
        return result;
    }

    // -------------------------------------------------------------------------
    inline Value NativeStructField_get(const Value& struct_value, U32 symId, NativeStructField_Cache& cache) {
        if (!struct_value.isAnyNativeStruct()) [[unlikely]] {
            Tools::errorf("Value is not a Struct! %s\n", struct_value.toString().c_str());
            return NaNValue;
        }

        uint16_t typeId = struct_value.getNativeStructTypeId();

        if (typeId == cache.typeId) [[likely]] {
            Value result = NaNValue;
            const auto& fieldCb = NativeStructRegistry::getFieldUnchecked(typeId, cache.fieldIndex);
            if (fieldCb.get  && fieldCb.get(struct_value,fieldCb.offset, result)) [[likely]] {
                return result;
            }
        }

        size_t idx = NativeStructRegistry::findFieldIndex(typeId, symId);
        if (idx == SIZE_MAX || idx >= UINT16_MAX) [[unlikely]] {
            Tools::errorf("Load Struct Field::Unknown Field: %s[%u] in struct: %s\n",
                          SymbolTable::getName(symId).c_str(), symId,
                          NativeStructRegistry::getTypeName(typeId));
            return NaNValue;
        }

        cache.typeId = typeId;
        cache.fieldIndex = static_cast<uint16_t>(idx);

        Value result = NaNValue;
        const auto* fieldCb = NativeStructRegistry::getFieldByIndex(typeId, cache.fieldIndex);
        if (!fieldCb || !fieldCb->get || !fieldCb->get(struct_value,fieldCb->offset, result)) [[unlikely]] {
            Tools::errorf("Load Struct Field::Getter failed for %s[%u] in struct: %s\n",
                          SymbolTable::getName(symId).c_str(), symId,
                          NativeStructRegistry::getTypeName(typeId));
        }
        return result;
    }
    // -------------------------------------------------------------------------
    // Setter
    // -------------------------------------------------------------------------
    inline bool NativeStructField_setCached(const Value& struct_value, uint16_t typeId, size_t fieldIndex, const Value& value) {
        const auto* fieldCb = NativeStructRegistry::getFieldByIndex(typeId, fieldIndex);

        if (!fieldCb || !fieldCb->set || !fieldCb->set(struct_value, fieldCb->offset,value)) [[unlikely]] {
            Tools::errorf("Save Struct Field (Cached)::Invalid field index [%zu] in struct: %s or invalid value: %s\n",
                          fieldIndex, NativeStructRegistry::getTypeName(typeId), value.toString().c_str());
            return false;
        }
        return true;
    }

    // -------------------------------------------------------------------------
    inline bool NativeStructField_set(const Value& struct_value, U32 symId, const Value& value, NativeStructField_Cache cache) {
        if (!struct_value.isAnyNativeStruct()) [[unlikely]] {
            Tools::errorf("Value is not a Struct! %s\n", struct_value.toString().c_str());
            return false;
        }

        uint16_t typeId = struct_value.getNativeStructTypeId();

        if (typeId == cache.typeId) [[likely]] {
            const auto& fieldCb = NativeStructRegistry::getFieldUnchecked(typeId, cache.fieldIndex);
            if (fieldCb.set && fieldCb.set(struct_value, fieldCb.offset,value)) [[likely]] {
                return true;
            }
        }

        size_t idx = NativeStructRegistry::findFieldIndex(typeId, symId);
        if (idx == SIZE_MAX || idx >= UINT16_MAX) [[unlikely]] {
            Tools::errorf("Save Struct Field::Unknown Field: %s[%u] in struct: %s\n",
                          SymbolTable::getName(symId).c_str(), symId,
                          NativeStructRegistry::getTypeName(typeId));
            return false;
        }

        cache.typeId = typeId;
        cache.fieldIndex = static_cast<uint16_t>(idx);


        const auto* fieldCb = NativeStructRegistry::getFieldByIndex(typeId, cache.fieldIndex);
        if (!fieldCb || !fieldCb->set || !fieldCb->set(struct_value, fieldCb->offset, value)) [[unlikely]] {
            Tools::errorf("Save Struct Field::Setter failed for %s[%u] in struct: %s (value: %s)\n",
                          SymbolTable::getName(symId).c_str(), symId,
                          NativeStructRegistry::getTypeName(typeId), value.toString().c_str());
            return false;
        }
        return true;
    }
    // -------------------------------------------------------------------------

}

