//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// MathFunc for to get Interpreter and ByteCode in Sync!
//-----------------------------------------------------------------------------
#include "Token.h"
#include "Value.h"

namespace DreiZehn {

    Value doBitwiseSlow(Value a, Value b, TokenType op) {
        uint32_t ta = a.getUInt();
        uint32_t tb = b.getUInt();
        uint32_t res = 0;
        switch (op) {
            case TokenType::BitAnd: res = ta & tb; break;
            case TokenType::BitOr:  res = ta | tb; break;
            case TokenType::BitXOr: res = ta ^ tb; break;
            case TokenType::SHL:    res = ta << (tb & 31); break;
            case TokenType::SHR:    res = ta >> (tb & 31); break;
            default: break;
        }
        return Value(Unsafe{}, QNAN_MASK | TAG_INT | static_cast<uint64_t>(res));
    }

    Value doModuloSlow(Value a, Value b) {
        double target_a = a.getDouble();
        double target_b = b.getDouble();
        if (target_b == 0.0) [[unlikely]] {
            return Value(std::numeric_limits<double>::quiet_NaN());
        }
        return Value(std::fmod(target_a, target_b));
    }

}
