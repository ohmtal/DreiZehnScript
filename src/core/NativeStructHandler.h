#pragma once

#include "core/Value.h"

namespace DreiZehn {

  inline  Value NativeStructField_get(const Value& struct_value,  U32 symId) {
        Value result = NaNValue;
        if (struct_value.isAnyNativeStruct()) {
            uint16_t typeId = struct_value.getNativeStructTypeId();
            const auto* fieldCb = DreiZehn::NativeStructRegistry::findField(typeId, symId);
            if (!fieldCb || !fieldCb->get(struct_value, result)) {
                Tools::errorf("Load Struct Field::Unknown Field: %s[%u] in struct: %s\n"
                            , SymbolTable::getName(symId).c_str()
                            , symId
                            , NativeStructRegistry::getTypeName(typeId));
            }
        } else {
            Tools::errorf("Value is not a Struct! %s", struct_value.toString().c_str());
        }
        return result;
    }



    inline bool NativeStructField_set(const Value& struct_value, U32 symId, const Value& value) {
        Value result = NaNValue;
        if (struct_value.isAnyNativeStruct()) {
            uint16_t typeId = struct_value.getNativeStructTypeId();
            const auto* fieldCb = DreiZehn::NativeStructRegistry::findField(typeId, symId);

            if (!fieldCb || !fieldCb->set(struct_value, value)) {
                Tools::errorf("Save Struct Field::Unknown Field: %s[%u] in struct: %s or invalid value:%s\n"
                        , SymbolTable::getName(symId).c_str()
                        , symId
                        , NativeStructRegistry::getTypeName(typeId)
                        , value.toString().c_str()
                        );
                return false;
            }
            return true;
        } else {
            Tools::errorf("Value is not a Struct! %s\n", struct_value.toString().c_str());
        }
        return false;
    }

    const char*  NativeStructField_toString(const Value& struct_value);
}

