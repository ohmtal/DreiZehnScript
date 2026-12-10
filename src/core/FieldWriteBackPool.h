//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#pragma once
// -------------------------------------------------------------------------
//      ----------- NATIV TYPES FOR evaluatePtr! -----------------
#ifdef DREIZEHN_NATIV_FIELD_TYPES
namespace DreiZehn {

struct PendingFieldWrite {
    Value shadowValue = NaNValue;
    ValueObject* targetObj = nullptr;
    uint32_t symbolId = 0;
};

struct FieldWriteBackPool {
    static constexpr size_t MAX_SLOTS = 16;
    PendingFieldWrite slots[MAX_SLOTS];
    size_t count = 0;

    Value* allocate(ValueObject* obj, uint32_t symbolId, const Value& initialVal) {
        if (count >= MAX_SLOTS) {
            flush();
        }
        auto& slot = slots[count++];
        slot.targetObj   = obj;
        slot.symbolId    = symbolId;
        slot.shadowValue = initialVal;
        return &slot.shadowValue;
    }

    void flush() {
        for (size_t i = 0; i < count; ++i) {
            if (slots[i].targetObj) {
                slots[i].targetObj->onSetField(slots[i].symbolId, slots[i].shadowValue);
            }
        }
        count = 0;
    }
};
// <<< NATIV
} //namespace DreiZehn
#endif
