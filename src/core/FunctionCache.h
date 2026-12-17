//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Function Cache
//-----------------------------------------------------------------------------
#pragma once
#include <functional>
#include "Types.h"

namespace DreiZehn {
    namespace FunctionMap{ struct  ScriptFunction;  using CallBack = std::function< bool ( ValueSpan, Value& )>; }

    // -------------------------------------------------------------
    // Function Cache
    // -------------------------------------------------------------

    enum class FunctionCacheKind : U8 {
        Empty = 0,
        CFunction,
        ScriptFunction
    };

    struct FunctionCache {
        static constexpr U32 InvalidFuncId = U32_MAX;

        U32 cachedFuncId = InvalidFuncId;
        FunctionCacheKind kind = FunctionCacheKind::Empty;

        union {
            FunctionMap::CallBack* cFunc = nullptr;
            FunctionMap::ScriptFunction* scriptFunc;
        } data;

        FunctionCacheKind resolve(U32 funcSymId);
        // FunctionCacheKind resolve(U32 funcSymId) {
        //     if (cachedFuncId == funcSymId && kind != FunctionCacheKind::Empty) [[likely]] {
        //         return kind;
        //     }
        //
        //     if (auto* cf = FunctionMap::GetCFunction(funcSymId)) {
        //         cachedFuncId = funcSymId;
        //         kind = FunctionCacheKind::CFunction;
        //         data.cFunc = cf;
        //         return kind;
        //     }
        //
        //     if (auto* sf = FunctionMap::GetScriptFunction(funcSymId)) {
        //         cachedFuncId = funcSymId;
        //         kind = FunctionCacheKind::ScriptFunction;
        //         data.scriptFunc = sf;
        //         return kind;
        //     }
        //
        //     return FunctionCacheKind::Empty;
        // }
    };


}
