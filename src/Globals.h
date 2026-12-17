//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Globals
//-----------------------------------------------------------------------------
#pragma once

#include "toolbox/Tools.h"
#include <vector>
#include <span>
#include <algorithm>
#include <functional>
#include <cstdint>

#if defined(_MSC_VER)
// Microsoft Visual Studio
#define FORCE_INLINE __forceinline
#define FORCE_NOINLINE __declspec(noinline)
#elif defined(__GNUC__) || defined(__clang__)
// GCC and Clang
#define FORCE_INLINE inline __attribute__((always_inline))
#define FORCE_NOINLINE __attribute__((noinline))
#else
// Fallback
#define FORCE_INLINE inline
#define FORCE_NOINLINE
#endif

// #if defined(__GNUC__) || defined(__clang__)
// #define COLD_NOINLINE __attribute__((cold, noinline))
// #elif defined(_MSC_VER)
// #define COLD_NOINLINE __declspec(noinline)
// #else
// #define COLD_NOINLINE
// #endif

#define COLD_NOINLINE  // WITHOUT ITS FASTER?! depends on CPU i guess ?
// #define COLD_NOINLINE_STATIC_VOID static COLD_NOINLINE void
#define COLD_NOINLINE_STATIC_VOID void

namespace DreiZehn {

    // static!
    #ifndef LOCALS_SIZE
    #define LOCALS_SIZE  65536
    #endif

    #ifndef ROOT_LOCALS_OFFSET
    #define ROOT_LOCALS_OFFSET  2048
    #endif
    // ------------------------------------------
    inline std::function<bool()> OnBreath = nullptr;
    inline bool BaseBreath() {
        if (OnBreath) {
            return OnBreath();
        }
        return true;
    }
    // ------------------------------------------

namespace Globals {
    inline bool ByteCodeMode = false;

    // ------
    inline bool shutDownRUNNING = false;
    // ------


#ifdef DREIZEHN_DEBUG
    inline  bool gDumpStateNodes = false; //Debug
    inline  bool gShowVariableDebug = false; //Debug
#endif
}


} //namespace DreiZehn
