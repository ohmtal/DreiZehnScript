//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// VM Structure
//-----------------------------------------------------------------------------
#pragma once
#include <vector>
#include <cstdint>
#include <cstring> //mem ...
#include "toolbox/Tools.h"
#include "core/Value.h"

namespace DreiZehn {


struct CallFrame {
    U32 mIP = 0;
    U32 mLocalsStartIndex = 0; // start of current locals
    U32 mLocalsCount = 0;      // locals count
    // S64 mConstansOffset = 0;   // offset of the constans
};

#define OP_NO_OP UINT32_MAX

#define OP_CODE_LIST \
/* Basic types & stack */ \
X(OP_GET_LOCAL,                1, "get local variable") \
X(OP_POP_STACK,                0, "pop stack top") \
X(OP_CONST,                    1, "push const to stack") \
X(OP_PUSH_VALUE,               0, "push value to stack") \
X(OP_JUMP,                     1, "unconditional jump") \
X(OP_JUMP_CLEAN_STACK,         2, "jump and clean stack") \
X(OP_JUMP_IF_TRUE_NO_POP,      1, "jump if true without popping") \
X(OP_JUMP_IF_FALSE_NO_POP,     1, "jump if false without popping") \
/* ..... */ \
X(OP_JUMP_IF_FALSE,            1, "jump if false") \
X(OP_JUMP_IF_TRUE,             1, "jump if true") \
X(OP_LESS_EQUAL,               0, "compare less equal") \
X(OP_LESS,                     0, "compare less") \
X(OP_GREATER,                  0, "compare greater") \
X(OP_GREATER_EQUAL,            0, "compare greater equal") \
X(OP_EQUAL,                    0, "compare equal") \
X(OP_NOT_EQUAL,                0, "compare not equal") \
/* ..... */ \
X(OP_BIT_AND,                  0, "bitwise AND") \
X(OP_BIT_OR,                   0, "bitwise OR") \
X(OP_BIT_XOR,                  0, "bitwise XOR") \
X(OP_SHL,                      0, "shift left") \
X(OP_SHR,                      0, "shift right") \
X(OP_MODULO,                   0, "modulo operation") \
X(OP_LOAD_VAR,                 1, "load global variable") \
X(OP_SAVE_VAR,                 1, "save global variable") \
/* ..... */ \
X(OP_PUSHPRT_LOCAL,            1, "set local variable pointer") \
X(OP_PUSHPTR_VAR,              1, "set global variable pointer") \
X(OP_SET_LOCAL,                1, "set local variable") \
X(OP_LOAD_OBJECT_FIELD,        1 + (2 * 2 /*sizeof(void*)*/), "load object field") \
X(OP_PUSHPTR_OBJECT_FIELD,     1 + (2 * 2 /*sizeof(void*)*/), "push object field pointer") \
X(OP_PUSHPTR_OBJECT_FIELD_GENERIC,     1 + (2 * 2 /*sizeof(void*)*/), "push object field pointer") \
X(OP_SAVE_OBJECT_FIELD,        1 + (2 * 2 /*sizeof(void*)*/), "save object field") \
X(OP_CALL_OBJECT_METHOD,       3, "call object method") \
/* ..... */ \
X(OP_PUSHPTR_OBJECT_METHOD,    2, "push object method assign pointer") \
X(OP_SAVE_OBJECT_METHOD,       2, "save object method") \
X(OP_LOAD_ARRAY,               0, "load array element") \
X(OP_LOAD_ARRAY_INDEX,         1, "load array element") \
X(OP_LOAD_ARRAY_SYMID,         1, "load array element") \
X(OP_PUSHPTR_ARRAY,            0, "push array element pointer") \
X(OP_PUSHPTR_ARRAY_INDEX,      1, "push array element pointer by index") \
X(OP_PUSHPTR_ARRAY_SYMID,      1, "push array element pointer by symId") \
/* ..... */ \
X(OP_SAVE_ARRAY,               0, "save array element") \
X(OP_CALL_C_FUNCTION,          0, "SPECIAL emittedCount variable") \
X(OP_CALL_C_FUNC_VOID,         0, "SPECIAL emittedCount variable") \
X(OP_CALL_SF_FUNCTION,         2,  "call script function") \
X(OP_CALL_LAMBDA_FUNCTION,     1,  "call a lambda script function") \
/*  X(OP_CALL_SF_METHOD,           3,  "call script method") */ \
X(OP_INC_LOCAL,                2, "increment local variable a++") \
X(OP_INC_PTR,                  1, "increment other variable a++") \
X(OP_UNARY_INC_LOCAL,          2, "increment local variable ++a") \
X(OP_UNARY_INC_PTR,            1, "increment other variable ++a") \
X(OP_ADD_LOCAL,                1, "add to local variable") \
X(OP_SUB_LOCAL,                1, "subtract from local variable") \
/* ..... */ \
X(OP_MUL_LOCAL,                1, "multiply local variable") \
X(OP_DIV_LOCAL,                1, "divide local variable") \
X(OP_ASSIGN_PTR,               1, "assign to the pointer") \
X(OP_ADD_PTR,                  1, "add to pointer variable") \
X(OP_SUB_PTR,                  1, "subtract pointer variable") \
X(OP_MUL_PTR,                  1, "multiply pointer variable") \
X(OP_DIV_PTR,                  1, "divide pointer variable") \
X(OP_ADD,                      0, "addition") \
/* ..... */ \
X(OP_SUB,                      0, "subtraction") \
X(OP_LOOP_INCREMENT_JUMP,      3, "increment loop and jump") \
X(OP_MUL,                      0, "multiplication") \
X(OP_DIV,                      0, "division") \
X(OP_NOT,                      0, "logical NOT") \
X(OP_BIT_NOT,                  0, "bitwise NOT") \
X(OP_FOR_RANGE,                2, "for range loop") \
X(OP_FOR_STEP_INIT,            3, "initialize for step loop") \
X(OP_FOR_EACH_INIT,            2, "initialize foreach loop") \
/* ..... */ \
X(OP_FOR_EACH_INCREMENT_JUMP,  2, "increment foreach and jump") \
X(OP_LOAD_OBJECT_FIELD_GENERIC, 1 + (2 * 2 /*sizeof(void*)*/), "load object field with skip cache!") \
X(OP_SAVE_OBJECT_FIELD_GENERIC, 1 + (2 * 2 /*sizeof(void*)*/), "save object field with skip cache!") \
X(OP_VALUE_PTR_PTR_TO_VALUE_PTR,   0, "translate to current stack pointer of a pointer to pointer") \
X(OP_VALUE_PTR_PTR_TO_VALUE,   0, "translate to current stack pointer of a pointer to value of a pointer") \
X(OP_CREATE_KEYVALUE,          0, "create key-value pair") \
X(OP_CONSTRUCT_VECTOR,         1, "create curly list to vector") \
X(OP_CONSTRUCT_ARRAY,          1, "create curly key value list to array") \
/* ..... */ \
X(OP_TUPLE_PROXY,              1, "generate push the right values to stack for assignment") \
X(OP_DUP,                      0, "duplicate the last Value on Stack") \
X(OP_RETURN,                   0, "return from function") \
X(OP_STR_CONCAT,               0, "string add (concat)") \
X(OP_EXIT,                     0, "exit interpreter") \
X(OP_INVALID,                  0, "invalid opcode fallback")


// ----- OpCodes from X Macro -----
#define X(name, args, comment) name,
enum OpCodes : uint32_t {
    OP_CODE_LIST
};
#undef X

// ----- OpCode Infos from X Macro -----
struct OpCodeInfo {
    const char* name;
    U32 emittedCount;
};

#define X(name, args, comment) {#name, args},
constexpr OpCodeInfo OpCodeInfos[] = {
    OP_CODE_LIST
};
#undef X


// #ifdef DREIZEHN_DEBUG
    size_t disassembleInstruction(const uint32_t* code, size_t offset, const S32 stk = -1
        , const size_t callstk = 0, const size_t localsSize = 0, const size_t startoffset = 0);
    void disassembleCode(const uint32_t* code, const size_t codeSize, const size_t startoffset = 0);

// void disassembleInstruction(const uint32_t* code, size_t offset, const S32 stk, const size_t callstk, size_t localsSize);
// #endif

// -----------------------------------------------------------------------------

struct RollBackMarker {
    size_t byteCodeSize = 0;
    size_t constantsSize = 0;
    bool touched = false;
};

// the code chunk
struct BytecodeChunk {
    std::vector<U32> mTape;
    ValueVector mConstants;

    U32 mLastOP = OP_NO_OP;
    RollBackMarker mRollBackMarker = {0, 0, false};

    void reset() {
        mConstants.clear();
        mTape.clear();
    }


    void touchRollBack() {
        mRollBackMarker.byteCodeSize = mTape.size();
        mRollBackMarker.constantsSize = mConstants.size();
        mRollBackMarker.touched = true;
    }
    // for event calls we roll back the last codes
    void rollBack() {
        if (!mRollBackMarker.touched) [[unlikely]] {
            return;
        }
        mRollBackMarker.touched = false;
        mTape.resize(mRollBackMarker.byteCodeSize);
        mConstants.resize(mRollBackMarker.constantsSize);
    }


    // U32 addConstant(Value val) {
    //
    //     mConstants.push_back(val);
    //     return static_cast<U32>(mConstants.size() - 1);
    // }
    U32 addConstant(const Value val) {
        for (size_t iter = 0; iter < mConstants.size(); iter++) {
            if (val == mConstants[iter])
                return static_cast<U32>(iter);
        }

        mConstants.push_back(val);
        return static_cast<U32>(mConstants.size() - 1);
    }

    // U32 emitValue(Value val) {
    //     U32 startIp = (U32)mByteCodes.size();
    //     mByteCodes.resize(startIp + 2);
    //     std::memcpy(&mByteCodes[startIp], &val, sizeof(Value));
    //     return startIp;
    // }
    U32 emitValue(const Value& val) {
        static_assert(sizeof(Value) <= 2 * sizeof(U32), "Value size missmatch! Only 8 bytes allowed.");

        U32 startIp = (U32)mTape.size();
        mTape.resize(startIp + 2);

        if (sizeof(Value) < 8) {
            mTape[startIp] = 0;
            mTape[startIp + 1] = 0;
        }

        std::memcpy(&mTape[startIp], &val, sizeof(Value));
        return startIp;
    }

    // U32 emitPointer(void* ptr) {
    //     U32 startIp = (U32)mByteCodes.size();
    //     mByteCodes.resize(startIp + 2);
    //
    //     std::memcpy(&mByteCodes[startIp], &ptr, sizeof(void*));
    //
    //     return startIp;
    // }
    U32 emitPointer(const void* ptr) {
        U32 startIp = (U32)mTape.size();
        size_t slotsNeeded = sizeof(void*) / sizeof(U32);
        mTape.resize(startIp + slotsNeeded);
        std::memcpy(&mTape[startIp], &ptr, sizeof(void*));
        return startIp;
    }


    U32 tell() {
        return (U32)mTape.size();
    }

    bool patch(U32 pos, U32 code) {
        if (pos >= mTape.size()) return false;
        mTape[pos] = code;
        return true;
    }


    bool patchPtr(U32 pos, void* ptr) {
        if ((pos + 2) >= mTape.size()) return false;
        std::memcpy(&mTape[pos], &ptr, sizeof(void*));
        return true;
    }

    U32 emitS32 (S32 op) {
        mTape.push_back(static_cast<U32>(op));
        return (U32)mTape.size() - 1;
    }

    U32 emitF32 (F32 op) {
        mTape.push_back(static_cast<U32>(op));
        return (U32)mTape.size() - 1;
    }

    U32 emitOP(U32 op) {
        mLastOP = op;
        mTape.push_back(op);
        return (U32)mTape.size() - 1;
    }

    U32 emit(U32 op) {
        mTape.push_back(op);
        return (U32)mTape.size() - 1;
    }

    U32 peek(U32 reverseOffset = 0) {
        if (mTape.size() - reverseOffset <=0) return OP_NO_OP;
        return mTape[mTape.size() - 1 - reverseOffset];
    }

};

} // namespace DreiZehn
