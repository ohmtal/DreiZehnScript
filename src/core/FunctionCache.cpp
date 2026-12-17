#include "FunctionCache.h"
#include "FunctionMap.h"

namespace DreiZehn {
    FunctionCacheKind FunctionCache::resolve(U32 funcSymId) {
        if (cachedFuncId == funcSymId && kind != FunctionCacheKind::Empty) [[likely]] {
            return kind;
        }

        if (auto* cf = FunctionMap::GetCFunction(funcSymId)) {
            cachedFuncId = funcSymId;
            kind = FunctionCacheKind::CFunction;
            data.cFunc = cf;
            return kind;
        }

        if (auto* sf = FunctionMap::GetScriptFunction(funcSymId)) {
            cachedFuncId = funcSymId;
            kind = FunctionCacheKind::ScriptFunction;
            data.scriptFunc = sf;
            return kind;
        }

        return FunctionCacheKind::Empty;
    }


}
