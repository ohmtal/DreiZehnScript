//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Globals
//-----------------------------------------------------------------------------
#pragma once
#include <vector>
#include <span>
#include <cinttypes>

#define U32_MAX UINT32_MAX
#define INVALID_ID UINT32_MAX

namespace DreiZehn {
    // ------------------------------------------
    // lazy types
    // ------------------------------------------
    typedef uint8_t  U8;
    typedef uint16_t U16;
    typedef uint32_t U32;
    typedef uint64_t U64;

    typedef int32_t  S32;
    typedef int64_t  S64;

    typedef float    F32;
    typedef double   F64;



    struct Value;
    using ValueVector = std::vector<Value>;
    using ValueSpan   = std::span<Value>;
    using ValueSpanConst   = std::span<const Value>;

    struct Token;
    using TokenVector = std::vector<Token>;

    // ------------------------------------------
    struct NativeStructField_Cache {
        uint16_t typeId = UINT16_MAX;
        uint16_t flatIndex = UINT16_MAX;
    };


    // ------------------------------------------

} //namespace DreiZehn
