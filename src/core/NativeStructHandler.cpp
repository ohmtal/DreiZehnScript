//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#include <cinttypes>
#include "core/Value.h"
#include "core/NativeStructRegistry.h"

namespace DreiZehn {

    const char*  NativeStructField_toString(const Value& struct_value) {
        if (struct_value.isAnyNativeStruct()) {
            uint16_t typeId = struct_value.getNativeStructTypeId();
            return NativeStructRegistry::getTypeName(typeId);
        } else {
            return "Not a Struct";
        }
    }

}

