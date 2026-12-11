//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#pragma once

//      ----------- NATIV TYPES FOR evaluatePtr! -----------------
#ifdef DREIZEHN_NATIV_FIELD_TYPES

#include "core/NativeStructHandler.h"

namespace DreiZehn {

struct PendingFieldWrite {
    Value shadowValue = NaNValue;
    ValueObject* targetObj = nullptr;
    Value targetNativeStruct = 0;
    uint32_t symbolId = 0;
};

struct FieldWriteBackPool {
    static constexpr size_t MAX_SLOTS = 32;
    PendingFieldWrite slots[MAX_SLOTS];
    size_t count = 0;

    Value* allocateNativeStructField(Value tgt, uint32_t symbolId, const Value& initialVal) {
        if (count >= MAX_SLOTS) {
            flush();
        }
        auto& slot = slots[count++];
        slot.targetNativeStruct = tgt;
        slot.targetObj   = nullptr;
        slot.symbolId    = symbolId;
        slot.shadowValue = initialVal;
        return &slot.shadowValue;
    }

    Value* allocate(ValueObject* obj, uint32_t symbolId, const Value& initialVal) {
        if (count >= MAX_SLOTS) {
            flush();
        }
        auto& slot = slots[count++];
        slot.targetNativeStruct = 0;
        slot.targetObj   = obj;
        slot.symbolId    = symbolId;
        slot.shadowValue = initialVal;
        return &slot.shadowValue;
    }

    void flush() {
        for (size_t i = 0; i < count; ++i) {
            if (slots[i].targetObj) {
                slots[i].targetObj->onSetField(slots[i].symbolId, slots[i].shadowValue);
            } else {
                NativeStructField_set(slots[i].targetNativeStruct,slots[i].symbolId,slots[i].shadowValue);
            }
        }
        count = 0;
    }
};
// <<< NATIV
} //namespace DreiZehn
#endif
