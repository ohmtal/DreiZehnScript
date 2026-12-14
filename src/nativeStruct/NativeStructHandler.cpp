//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#include <cinttypes>
#include "core/Value.h"
#include "NativeStructRegistry.h"

namespace DreiZehn {

    const std::string NativeStructField_toString(const Value& struct_value) {
        if (struct_value.isAnyNativeStruct()) {
            uint16_t typeId = struct_value.getNativeStructTypeId();
            return NativeStructRegistry::structToString(typeId, struct_value).c_str();
        } else {
            return "Not a Struct";
        }
    }

}

