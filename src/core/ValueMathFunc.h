//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// MathFunc for to get Interpreter and ByteCode in Sync!
// NOTE: FORCE_INLINE cause bloat - so it's slower!
//-----------------------------------------------------------------------------

#pragma once

#include "Token.h"
#include "Value.h"

namespace DreiZehn {

    // -------------------------------------------------------------------------
    // Float Math
    // -------------------------------------------------------------------------
    template<TokenType Op>
    inline Value doFloatMath(Value a, Value b) {
        double target_a = a.isDouble() ? a.asFastDouble() : (a.isInt() ? static_cast<double>(a.asFastInt()) : a.getDouble());
        double target_b = b.isDouble() ? b.asFastDouble() : (b.isInt() ? static_cast<double>(b.asFastInt()) : b.getDouble());

        if constexpr (Op == TokenType::Plus) {
            uint64_t result_bits = std::bit_cast<uint64_t>(target_a + target_b);
            return Value(Unsafe{}, result_bits);
        }
        else if constexpr (Op == TokenType::Minus) {
            uint64_t result_bits = std::bit_cast<uint64_t>(target_a - target_b);
            return Value(Unsafe{}, result_bits);
        }
        else if constexpr (Op == TokenType::Mul) {
            uint64_t result_bits = std::bit_cast<uint64_t>(target_a * target_b);
            return Value(Unsafe{}, result_bits);
        }
        else if constexpr (Op == TokenType::Div) {
            if (target_b == 0.0) [[unlikely]] return NaNValue ;
            uint64_t result_bits = std::bit_cast<uint64_t>(target_a / target_b);
            return Value(Unsafe{}, result_bits);
        }
    }
    // -------------------------------------------------------------------------
    // Unary Math
    // -------------------------------------------------------------------------
    template<TokenType Op>
    inline Value doUnAryMath(Value a) {
        if constexpr (Op == TokenType::Minus) {
            double target_a = a.isDouble() ? a.asFastDouble() : (a.isInt() ? static_cast<double>(a.asFastInt()) : a.getDouble());
            uint64_t result_bits = std::bit_cast<uint64_t>(target_a * -1);
            return Value(Unsafe{}, result_bits);
        }
        else if constexpr (Op == TokenType::Not) {
            return Value(!a.getBool());
        }
        else if constexpr (Op == TokenType::Tilde) {
            if (a.isInt()) [[likely]] {
                U32 res = ~(static_cast<uint32_t>(a.asFastInt()));
                return Value(Unsafe{}, QNAN_MASK | TAG_INT | static_cast<uint64_t>(res));
            }
            return Value (~a.getUInt());
        }
        // unhandled!
        return NaNValue;
    }
    // -------------------------------------------------------------------------
    // Bitwise
    // -------------------------------------------------------------------------
    Value doBitwiseSlow(Value a, Value b, TokenType op);

    template<TokenType Op>
    inline Value doBitwiseOp(Value a, Value b) {
        if (a.isInt() && b.isInt()) [[likely]] {
            uint32_t ta = static_cast<uint32_t>(a.asFastInt());
            uint32_t tb = static_cast<uint32_t>(b.asFastInt());
            uint32_t res = 0;
            if constexpr (Op == TokenType::BitAnd) res = ta & tb;
            else if constexpr (Op == TokenType::BitOr) res = ta | tb;
            else if constexpr (Op == TokenType::BitXOr) res = ta ^ tb;
            else if constexpr (Op == TokenType::SHL) res = ta << (tb & 31);
            else if constexpr (Op == TokenType::SHR) res = ta >> (tb & 31);

            return Value(Unsafe{}, QNAN_MASK | TAG_INT | static_cast<uint64_t>(res));
        }
        return doBitwiseSlow(a, b, Op);
    }

    // -------------------------------------------------------------------------
    // Module
    // -------------------------------------------------------------------------
    Value doModuloSlow(Value a, Value b);

    inline Value doModulo(Value a, Value b) {
        if (a.isInt() && b.isInt()) [[likely]] {
            int32_t tb = b.asFastInt();
            if (tb == 0) [[unlikely]] return Value(std::numeric_limits<double>::quiet_NaN());
            uint32_t res = static_cast<uint32_t>(a.asFastInt() % tb);
            return Value(Unsafe{}, QNAN_MASK | TAG_INT | static_cast<uint64_t>(res));
        }
        return doModuloSlow(a, b);
    }
    // -------------------------------------------------------------------------
    // Compare
    // -------------------------------------------------------------------------

    template<TokenType Op>
    inline Value doCompare(Value a, Value b) {
        double target_a = a.isDouble() ? a.asFastDouble() : (a.isInt() ? static_cast<double>(a.asFastInt()) : a.getDouble());
        double target_b = b.isDouble() ? b.asFastDouble() : (b.isInt() ? static_cast<double>(b.asFastInt()) : b.getDouble());
        bool res = false;

        if constexpr (Op == TokenType::Greater) {
            res = target_a > target_b;
        }
        else if constexpr (Op == TokenType::GreaterEqual) {
            res = target_a >= target_b;
        }
        else if constexpr (Op == TokenType::Less) {
            res = target_a < target_b;
        }
        else if constexpr (Op == TokenType::LowerEqual) {
            res = target_a <= target_b;
        }

        uint64_t result_bits = QNAN_MASK | TAG_INT | static_cast<uint64_t>(res ? 1 : 0);
        return Value(Unsafe{}, result_bits);
    }

    template<bool Negate = false>
    inline Value doEqual(Value a, Value b) {
        bool res = false;

        // // if (a.isDouble() && b.isDouble()) [[likely]] {
        // //     res = (a.asFastDouble() == b.asFastDouble());
        // // }
        // // else if (a.isInt() && b.isInt()) {
        // //     res = (a.asFastInt() == b.asFastInt());
        // // }
        // // else if ((a.isInt() || a.isDouble()) && (b.isInt() || b.isDouble())) {
        // //     res = (a.getDouble() == b.getDouble());
        // // }
        // // else if (a.isString() && b.isString()) {
        // //     res = (a.getStringRef() == b.getStringRef());
        // // }
        // // else if (a.isObjectPointer() && b.isObjectPointer()) {
        // //     res = (a.asPointer() == b.asPointer());
        // // }
        // // else res = (a == b); //NaN==NaN for example

        if ((a.isInt() || a.isDouble()) && (b.isInt() || b.isDouble())) {
            res = (a.getDouble() == b.getDouble());
        }
        else res = (a == b); //should work for any other!!!

        if constexpr (Negate) {
            res = !res;
        }

        uint64_t result_bits = QNAN_MASK | TAG_INT | static_cast<uint64_t>(res ? 1 : 0);
        return Value(Unsafe{}, result_bits);
    }
}
