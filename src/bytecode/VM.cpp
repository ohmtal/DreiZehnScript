//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#define COMPUTED_GOTO // default on for gcc and clang
// #define DREIZEHN_VM_STATS // NOTE: tesing most used OP Codes
//-----------------------------------------------------------------------------
// The power machine :)
//  1. Build AST
//  2. chunk.rawInstructions
//  3. threadChunk(chunk)
//  4. runDirectThreadedVM(chunk)

//-----------------------------------------------------------------------------
#include <vector>
#include <iostream>
#include <cstring>
#include <cmath>

#include "VM.h"
#include "VMStructure.h"
#include "Environment.h"

#include "core/AstNode.h"
#include "core/FunctionMap.h"
#include "core/BaseObjects.h"
#include "core/VectorFunctions.h"
#include "core/ValueMathFunc.h"
#include "core/GarbageCollection.h"

#include "nativeStruct/NativeStructHandler.h"

namespace DreiZehn {
    Value VM::runVM(Environment& env, BytecodeChunk& chunk, U32 numLocals, U32 offset) {
        Tools::errorf("VM is disabled at the moment");
        return NaNValue;
    }
/*
    //-----------------------------------------------------------------------------
    void PrintVMError(const U32 ip, const U32 opcode,  const std::string& p1,
                       const std::string& p2 = "", const std::string& p3 = ""){

        Tools::errorf("VM Runtime Error in %s  [IP:%u]\n\tMessage: %s %s %s\n"
        , OpCodeInfos[opcode].name, ip
        , p1.c_str()
        , p2.c_str()
        , p3.c_str()
        );

    }

    //-----------------------------------------------------------------------------
    Value ConstructArray(Value* values, U32 argCount) {
        ValueVector evaluatedArgs;
        evaluatedArgs.reserve(argCount);
        // for (int i = (int)argCount - 1; i >= 0; i--) {
        for (int i = 0; i < argCount; i++) {
            Value arg = values[i];
            // if (arg.isObjectPointer()) {
            //     arg.asPointerObject()->setAssigned(true);
            // }
            arg.Assign();

            evaluatedArgs.push_back(arg);
        }
        ArrayObject* arr = new ArrayObject(evaluatedArgs);
        return(Value(arr));
    }
    //-----------------------------------------------------------------------------
    Value ConstructVector(Value* values, U32 argCount) {
        VectorValueObject* arr = new VectorValueObject();
        arr->reserveElements(argCount);
        // for (int i = (int)argCount - 1; i >= 0; i--) {
        for (int i = 0; i < argCount; i++) {
            Value arg = values[i];
            arr->pushElement(arg);
        }
        return Value(arr);
    }

    //-----------------------------------------------------------------------------
    bool getArrayIsString(const Value& varValue, U32 index, Value& resultValue ) {
        if (varValue.isString() )  {
            const std::string& str = varValue.getStringRef();
            if (index >= str.length()) {
                return false;
            }
            std::string result(1, static_cast<char>(str[index]));
            resultValue=Value(result);
            return true;
        }
        return false;
    }

    //-----------------------------------------------------------------------------
    #ifdef DREIZEHN_NATIV_FIELD_TYPES
    inline Value* getObjectFieldPtr(const Environment& env, ValueObject* obj, U32 mFieldSymbolId, bool& doCache)
    {
        Value* valPtr= obj->onGetFieldPtr(mFieldSymbolId);
        if (!valPtr) {
            env.mFieldWriteBackPool->flush(); //NOTE FLUSH BEFORE READ
            Value currentVal;
            if (obj->onGetField(mFieldSymbolId, currentVal)) {
                return env.mFieldWriteBackPool->allocate(obj, mFieldSymbolId, currentVal);
            }
        } else {
            doCache = true;
        }
        return valPtr;
    }
    #endif

    //-----------------------------------------------------------------------------



    #ifndef MAX_BC_STACK_SIZE
    #define MAX_BC_STACK_SIZE  4096
    #endif




    #ifdef DREIZEHN_DEBUG
    #define PUSH_STACK(val) \
    do { \
        if (_STK >= MAX_BC_STACK_SIZE) { \
            env.PrintRuntimeError("VM Stack Overflow!"); \
            exit(1); \
        } \
        vmStack[_STK++] = (val); \
    } while(0)
    #else
    #define PUSH_STACK(val) (vmStack[_STK++] = (val))
    #endif

    #ifdef DREIZEHN_DEBUG
    #define POP_STACK() \
    ((_STK < 1) ? (env.PrintRuntimeError("VM Stack Underflow!\n"), exit(1), vmStack[0]) : vmStack[--_STK])
    #else
    #define POP_STACK() (vmStack[--_STK])
    #endif

    // #define POP_STACK()          (vmStack[--_STK])
    #define PEEK_STACK(distance) (vmStack[_STK - 1 - (distance)])
    #define STACK_SIZE()         (_STK)

    #define ADVANCE_U32() code[ip++]
    #define ADVANCE_S32() static_cast<S32>(code[ip++])
    #define ADVANCE_F32() static_cast<F32>(code[ip++])
    #define PEEK_U32() code[ip]
    #define PEEK_S32() static_cast<S32>(code[ip])
    #define PEEK_F32() static_cast<F32>(code[ip])

    #define SKIP_PTR() (ip += 2)





    #define THROW_VM_ERROR(...) \
    do { \
        PrintVMError(__VA_ARGS__); \
        env.setFatalError(true); \
        goto handle_OP_EXIT; \
    } while (0)

// -----------------------------------------------------------------------------
Value VM::runVM(Environment& env, BytecodeChunk& chunk, U32 numLocals, U32 offset) {
    // #if defined(DREIZEHN_DEBUG) && defined(DEBUG_TRACE_EXECUTION)
    #if defined(DEBUG_TRACE_EXECUTION)
        dumpTape();
    #endif

    // if (env.isByteCodeRunning()) {
    //     Tools::errorf("-------------- Sorry. ByteCode machine is running! --------------\n");
    //     Tools::errorf("--- Use Events like in BaseFlux Demo or stay with Interpreter ---\n");
    //     Tools::errorf("-----------------------------------------------------------------\n");
    //
    //     return NaNValue;
    // }
    env.assignByteCodeInstance(true);



    if (chunk.mTape.empty()) {
        return Value(0.0);
    }
    // -----------------------
    // stack register
    S32 _STK = 0;
    // // // Value vmStack[MAX_BC_STACK_SIZE] = {0};
    ValueVector vmStack;
    vmStack.resize(MAX_BC_STACK_SIZE);

    // Benchmark optimize
    #ifdef DREIZEHN_VM_STATS
    int64_t op_counter[OP_INVALID] = {0};
    #endif

    uint32_t  ip = offset;
    uint32_t* code = chunk.mTape.data();
    size_t codeSize = chunk.mTape.size();

    #ifdef DEBUG_TRACE_EXECUTION
        Tools::printf("----- Running chunk size: %zu, offset: %d ----- \n", codeSize, offset);
    #endif
    // -----------------------
    std::vector<CallFrame> callFrame;
    callFrame.push_back({ip, 0, numLocals});
    CallFrame* curFrame = &callFrame.back();

    // ValueVectorlocals;
    // if (mLocals.size() == 0) mLocals.resize(LOCALS_SIZE);

    // -----------------------
#if defined(COMPUTED_GOTO) && (defined(__GNUC__) || defined(__clang__))
    // --- GCC / Clang (Computed Goto) ---
    #define X(name, args, comment) &&handle_##name,
    constexpr void* dispatch_table[] = {
        OP_CODE_LIST
    };
    #undef X

    #define TARGET(name)        handle_##name:
    //----------------
    // DISPATCHER :
    #ifdef DREIZEHN_VM_STATS
    #define DISPATCH() \
    do { \
        U32 op = ADVANCE_U32(); \
        op_counter[op]++;  \
        goto *dispatch_table[op]; \
    } while(0)

    #define DISPATCH_OPCODE(op) \
    do { \
        op_counter[op]++;  \
        goto *dispatch_table[op]; \
    } while(0)
    #else

    // magic macro:
    #ifdef DEBUG_TRACE_EXECUTION
    #define DISPATCH() \
    do { \
        disassembleInstruction(code, ip, _STK, callFrame.size(), callFrame.back().mLocalsCount); \
        goto *dispatch_table[ADVANCE_U32()]; \
    } while(0)

    #define DISPATCH_OPCODE(op) \
    do { \
        disassembleInstruction(code, ip, _STK, callFrame.size(), callFrame.back().mLocalsCount); \
        goto *dispatch_table[op]; \
    } while(0)

    #else
    #define DISPATCH() goto *dispatch_table[ADVANCE_U32()]
    #define DISPATCH_OPCODE(op) goto *dispatch_table[op]
    #endif

    #endif
    //----------------



    DISPATCH();

#else
    // --- MSVC / Krempel ---
    #define TARGET(name)        case name:
    #define DISPATCH()          { current_op = tape[pc++]; goto vm_dispatch; }
    #define DISPATCH_OPCODE(op) { current_op = (op); goto vm_dispatch; }


    uint32_t current_op = tape[pc++];
    vm_dispatch:
    switch (current_op) {
#endif

    // -------------------------------
    TARGET(OP_CONST) {
        PUSH_STACK(chunk.mConstants[ADVANCE_U32()]);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_PUSH_VALUE) {
        // PUSH_STACK(ADVANCE_VALUE());
        PUSH_STACK(advance_value(code, ip));
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_JUMP) {
        ip = PEEK_U32();
        DISPATCH();
    }

    TARGET(OP_JUMP_CLEAN_STACK){
        U32 count = ADVANCE_U32();
        ip = PEEK_U32();
        for (U32 i = 0; i < count; i++ ) {
            (void) POP_STACK();
        }
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_JUMP_IF_TRUE_NO_POP) {
        Value condition = PEEK_STACK(0);

        if (condition.getBool() ) {
            ip = PEEK_U32();
        } else {
            ip++; //contiune
        }
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_JUMP_IF_FALSE_NO_POP) {
        Value condition = PEEK_STACK(0);

        if (!condition.getBool()) {
            ip = PEEK_U32();
        } else {
            ip++; //contiune
        }
        DISPATCH();
    }

    // -------------------------------
    TARGET(OP_JUMP_IF_FALSE) {
        Value condition = POP_STACK();

        if (!condition.getBool()) {
            ip = PEEK_U32();
        } else {
            ip++; //contiune
        }
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_JUMP_IF_TRUE) {
        Value condition = POP_STACK();
        if (condition.getBool()) {
            ip = PEEK_U32();
        } else {
            ip++; //contiune
        }
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_LESS) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doCompare<TokenType::Less>(a,b);
        DISPATCH();

    }

    // -------------------------------------------------------------------------
    TARGET(OP_LESS_EQUAL) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doCompare<TokenType::LowerEqual>(a,b);
        DISPATCH();

    }

    // -------------------------------
    TARGET(OP_GREATER) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doCompare<TokenType::Greater>(a,b);
        DISPATCH();


    }

    // -------------------------------------------------------------------------
    TARGET(OP_GREATER_EQUAL) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doCompare<TokenType::GreaterEqual>(a,b);
        DISPATCH();

    }

    // -------------------------------
    TARGET(OP_EQUAL) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doEqual<false>(a,b);
        DISPATCH();

    }
    // -------------------------------
    TARGET(OP_NOT_EQUAL) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doEqual<true>(a,b);
        DISPATCH();

    }
    // // -------------------------------
    TARGET(OP_BIT_AND) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doBitwiseOp<TokenType::BitAnd>(a,b);
        DISPATCH();

    }
    // -------------------------------
    TARGET(OP_BIT_OR) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doBitwiseOp<TokenType::BitOr>(a,b);
        DISPATCH();

    }
    // -------------------------------
    TARGET(OP_BIT_XOR) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doBitwiseOp<TokenType::BitXOr>(a,b);
        DISPATCH();

    }
    // -------------------------------
    TARGET(OP_SHL) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doBitwiseOp<TokenType::SHL>(a,b);
        DISPATCH();

    }
    // -------------------------------
    TARGET(OP_SHR) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doBitwiseOp<TokenType::SHR>(a,b);
        DISPATCH();

    }

    // -------------------------------
    TARGET(OP_MODULO) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);
        a = doModulo(a,b);
        DISPATCH();
    }
    // -------------------------------------------------------------------------
    // Global variable
    // -------------------------------------------------------------------------
    TARGET(OP_LOAD_VAR){
        U32 varRegister = ADVANCE_U32();
        PUSH_STACK(env.getGlobal(varRegister));
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_PUSHPTR_VAR) {
        U32 varRegister = ADVANCE_U32();
        PUSH_STACK(&env.getGlobal(varRegister));
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_SAVE_VAR){
        U32 varRegister = ADVANCE_U32();
        Value& a = env.getGlobal(varRegister);
        _set_var_pointer_value(&a, PEEK_STACK(0));
        DISPATCH();
    }
    // -------------------------------------------------------------------------
    // Object Field
    // -------------------------------------------------------------------------
    TARGET(OP_LOAD_OBJECT_FIELD) {

        U32 fieldSymId = ADVANCE_U32();
        U32 saveObjPtrPos = ip;
        void* rawObjectPtr =  advance_ptr(code,ip);
        U32 saveFieldPtrPos = ip;
        void* rawFieldValuePtr =  advance_ptr(code,ip);
        bool doCache = true;


        Value& stackValue = PEEK_STACK(0);
        if (!stackValue.isObjectPointer()) [[unlikely]] {
#ifdef DREIZEHN_NATIV_FIELD_TYPES
            env.mFieldWriteBackPool->flush(); //NOTE FLUSH ON METHOD !
            // NOTE NATIVE FIELD REWRITE!!
            if (stackValue.isAnyNativeStruct()) {
                ip = saveObjPtrPos - 2;
                code[ip] = OP_LOAD_OBJECT_FIELD_GENERIC;
                DISPATCH();
            }
#endif

            THROW_VM_ERROR(ip, OP_LOAD_OBJECT_FIELD,"Object not found:",stackValue.toString());
            stackValue = NaNValue;
            DISPATCH();
        }
        ValueObject* obj = stackValue.asPointerObject();
        Value* fieldValuePtr = nullptr;
        if ( rawObjectPtr == (void*) obj ) [[likely]] {
            fieldValuePtr = static_cast<Value*>(rawFieldValuePtr);
        } else {
            #ifdef DREIZEHN_NATIV_FIELD_TYPES
                fieldValuePtr = getObjectFieldPtr(env,obj,fieldSymId,doCache);
            #else
                fieldValuePtr = obj->onGetFieldPtr(fieldSymId);
            #endif
            if (rawObjectPtr) {
                code[saveObjPtrPos - 2] = OP_LOAD_OBJECT_FIELD_GENERIC;
            }
            if (!fieldValuePtr) [[unlikely]] {
                THROW_VM_ERROR(ip, OP_LOAD_OBJECT_FIELD, "Object have no field named:",
                             stackValue.toString(),
                             SymbolTable::getName(fieldSymId));
                stackValue = NaNValue;
                DISPATCH();
            }
            #ifdef DREIZEHN_NATIV_FIELD_TYPES
            if (doCache)
            #endif
            {
                patch_ptr(code, saveObjPtrPos, obj);
                patch_ptr(code, saveFieldPtrPos, fieldValuePtr);
            }
        }
        stackValue = *fieldValuePtr;

        DISPATCH();
    }

    TARGET(OP_LOAD_OBJECT_FIELD_GENERIC) {

        U32 fieldSymId = ADVANCE_U32();
        SKIP_PTR();
        SKIP_PTR();

        Value& stackValue = PEEK_STACK(0);


        if (!stackValue.isObjectPointer()) [[unlikely]] {
#ifdef DREIZEHN_NATIV_FIELD_TYPES
            // NOTE NativeStruct
            if (stackValue.isAnyNativeStruct()) {
                stackValue = NativeStructField_get(stackValue,fieldSymId);
                DISPATCH();
            }
#endif
            THROW_VM_ERROR(ip, OP_LOAD_OBJECT_FIELD_GENERIC,"RunTime Error: Object not found:",stackValue.toString());
            stackValue = NaNValue;
            DISPATCH();
        }
        ValueObject* obj = stackValue.asPointerObject();

        Value* fieldValuePtr = nullptr;
        #ifdef DREIZEHN_NATIV_FIELD_TYPES
        bool doCache = false;
        fieldValuePtr = getObjectFieldPtr(env,obj,fieldSymId,doCache);
        #else
        fieldValuePtr = obj->onGetFieldPtr(fieldSymId);
        #endif
        if (!fieldValuePtr) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_LOAD_OBJECT_FIELD_GENERIC, "Object have no field named:",
                         stackValue.toString(),
                         SymbolTable::getName(fieldSymId));
            stackValue = NaNValue;
            DISPATCH();
        }
        stackValue =  *fieldValuePtr;

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_PUSHPTR_OBJECT_FIELD) {

        U32 fieldSymId = ADVANCE_U32();
        U32 saveObjPtrPos = ip;
        void* rawObjectPtr =  advance_ptr(code,ip);
        U32 saveFieldPtrPos = ip;
        void* rawFieldValuePtr =  advance_ptr(code,ip);
        bool doCache = true;

        Value& stackValue = PEEK_STACK(0);

        if (!stackValue.isObjectPointer()) [[unlikely]] {
#ifdef DREIZEHN_NATIV_FIELD_TYPES
            // NOTE NATIVE FIELD REWRITE!!
            if (stackValue.isAnyNativeStruct()) {
                ip = saveObjPtrPos - 2;
                code[ip] = OP_PUSHPTR_OBJECT_FIELD_GENERIC;
                DISPATCH();
            }
#endif
            THROW_VM_ERROR(ip, OP_PUSHPTR_OBJECT_FIELD, "Object not found:",stackValue.toString());
            DISPATCH();
        }

        ValueObject* obj = stackValue.asPointerObject();
        Value* fieldValuePtr = nullptr;
        if ( rawObjectPtr == (void*) obj ) [[likely]]{
            fieldValuePtr = static_cast<Value*>(rawFieldValuePtr);
            stackValue = fieldValuePtr;
            DISPATCH();
        } else {
            #ifdef DREIZEHN_NATIV_FIELD_TYPES
            fieldValuePtr = getObjectFieldPtr(env,obj,fieldSymId,doCache);
            #else
            fieldValuePtr = obj->onGetFieldPtr(fieldSymId);
            #endif
            if (rawObjectPtr) {
                code[saveObjPtrPos - 2] = OP_PUSHPTR_OBJECT_FIELD_GENERIC;
            }
            if (!fieldValuePtr) [[unlikely]] {
                THROW_VM_ERROR(ip, OP_PUSHPTR_OBJECT_FIELD, "Object have no field named:",
                             stackValue.toString(),
                             SymbolTable::getName(fieldSymId));
                stackValue = NaNValue;
                DISPATCH();
            }
            #ifdef DREIZEHN_NATIV_FIELD_TYPES
            if (doCache)
            #endif
            {
                patch_ptr(code,saveObjPtrPos, obj);
                patch_ptr(code,saveFieldPtrPos, fieldValuePtr);
            }

            stackValue = fieldValuePtr;
        }

        DISPATCH();
    }

    TARGET(OP_PUSHPTR_OBJECT_FIELD_GENERIC) {

        U32 fieldSymId = ADVANCE_U32();
        SKIP_PTR();
        SKIP_PTR();

        Value& stackValue = PEEK_STACK(0);


        if (!stackValue.isObjectPointer()) [[unlikely]] {
#ifdef DREIZEHN_NATIV_FIELD_TYPES
            if (stackValue.isAnyNativeStruct()) {
                env.mFieldWriteBackPool->flush();
                Value nativValue = NativeStructField_get(stackValue,fieldSymId);
                stackValue =  env.mFieldWriteBackPool->allocateNativeStructField(stackValue,fieldSymId,nativValue);
                DISPATCH();
            }
#endif
            THROW_VM_ERROR(ip, OP_PUSHPTR_OBJECT_FIELD_GENERIC, "Object not found:",stackValue.toString());
            DISPATCH();
        }

        ValueObject* obj = stackValue.asPointerObject();
        Value* fieldValuePtr = nullptr;
        #ifdef DREIZEHN_NATIV_FIELD_TYPES
        bool doCache = false;
        fieldValuePtr = getObjectFieldPtr(env,obj,fieldSymId,doCache);
        #else
        fieldValuePtr = obj->onGetFieldPtr(fieldSymId);
        #endif
        if (!fieldValuePtr) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_SAVE_OBJECT_FIELD_GENERIC, "Object have no field named:",
                         stackValue.toString(),
                         SymbolTable::getName(fieldSymId));
            DISPATCH();
        }

        stackValue = fieldValuePtr;

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_SAVE_OBJECT_FIELD) {

        U32 fieldSymId = ADVANCE_U32();
        U32 saveObjPtrPos = ip;
        void* rawObjectPtr =  advance_ptr(code,ip);
        U32 saveFieldPtrPos = ip;
        void* rawFieldValuePtr =  advance_ptr(code,ip);
        bool doCache = true;

        const Value objectValue = POP_STACK();
        if (!objectValue.isObjectPointer()) [[unlikely]] {
#ifdef DREIZEHN_NATIV_FIELD_TYPES
            // NOTE NATIVE FIELD REWRITE!!
            if (objectValue.isAnyNativeStruct()) {
                ip = saveObjPtrPos - 2;
                code[ip] = OP_SAVE_OBJECT_FIELD_GENERIC;
                // need to push again :/
                PUSH_STACK(objectValue);
                DISPATCH();
            }
#endif

            THROW_VM_ERROR(ip, OP_SAVE_OBJECT_FIELD, "Object not found:",objectValue.toString());
            DISPATCH();
        }

        ValueObject* obj = objectValue.asPointerObject();
        Value* fieldValuePtr = nullptr;
        if ( rawObjectPtr == (void*) obj ) [[likely]]{
            fieldValuePtr = static_cast<Value*>(rawFieldValuePtr);
        } else {
            #ifdef DREIZEHN_NATIV_FIELD_TYPES
            fieldValuePtr = getObjectFieldPtr(env,obj,fieldSymId,doCache);
            #else
            fieldValuePtr = obj->onGetFieldPtr(fieldSymId);
            #endif
            if (rawObjectPtr) {
                //we had cached once before so cache is not usable here ...
                code[saveObjPtrPos - 2] = OP_SAVE_OBJECT_FIELD_GENERIC;
            }
            if (!fieldValuePtr) [[unlikely]] {
                THROW_VM_ERROR(ip, OP_SAVE_OBJECT_FIELD, "Object have no field named:",
                             objectValue.toString(),
                             SymbolTable::getName(fieldSymId));
                DISPATCH();
            }
            #ifdef DREIZEHN_NATIV_FIELD_TYPES
            if (doCache)
            #endif
            {
                patch_ptr(code,saveObjPtrPos, obj);
                patch_ptr(code,saveFieldPtrPos, fieldValuePtr);
            }
        }

        _set_var_pointer_value(fieldValuePtr, PEEK_STACK(0));

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_SAVE_OBJECT_FIELD_GENERIC) {

        U32 fieldSymId = ADVANCE_U32();
        SKIP_PTR();
        SKIP_PTR();

        const Value objectValue = POP_STACK();
        Value& stackValue = PEEK_STACK(0);



        if (!objectValue.isObjectPointer()) [[unlikely]] {
#ifdef DREIZEHN_NATIV_FIELD_TYPES
            // NOTE NativeStruct
            if (objectValue.isAnyNativeStruct()) {
                stackValue = NativeStructField_set(objectValue,fieldSymId,stackValue);
                DISPATCH();
            }
#endif
            THROW_VM_ERROR(ip, OP_SAVE_OBJECT_FIELD_GENERIC, "Object not found:",objectValue.toString());
            DISPATCH();
        }

        ValueObject* obj = objectValue.asPointerObject();
        Value* fieldValuePtr = nullptr;
        #ifdef DREIZEHN_NATIV_FIELD_TYPES
        bool doCache = false;
        fieldValuePtr = getObjectFieldPtr(env,obj,fieldSymId,doCache);
        #else
        fieldValuePtr = obj->onGetFieldPtr(fieldSymId);
        #endif
        if (!fieldValuePtr) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_SAVE_OBJECT_FIELD_GENERIC, "Object have no field named:",
                         objectValue.toString(),
                         SymbolTable::getName(fieldSymId));
            DISPATCH();
        }

        _set_var_pointer_value(fieldValuePtr,stackValue);

        DISPATCH();
    }
    // -------------------------------------------------------------------------
    // Object methods
    // -------------------------------------------------------------------------
    handle_OP_CALL_OBJECT_METHOD : {
        // pull method name id
        U32 symID = ADVANCE_U32();
        U32 argCount = ADVANCE_U32();
        U32* sfLoopUpPtr = &PEEK_U32();
        U32 skipSF = ADVANCE_U32();

        #ifdef DREIZEHN_NATIV_FIELD_TYPES
        env.mFieldWriteBackPool->flush(); //NOTE FLUSH ON METHOD !
        #endif

        Value objectValue = POP_STACK();
        if (!objectValue.isObjectPointer()) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_CALL_OBJECT_METHOD, "Object not found:",objectValue.toString());
            PUSH_STACK(NaNValue);
            DISPATCH();
        }
        ValueObject* obj = objectValue.asPointerObject();
        if (!obj) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_CALL_OBJECT_METHOD, "Object INVALID:",objectValue.toString());
            PUSH_STACK(NaNValue);
            DISPATCH();
        }
        {

            // holy cow crossing fingers!
            if (!skipSF) {
                FunctionMap::ScriptFunction* sf = obj->getScriptMethod(symID);

                //--------------------------------------------------------------
                // need do check it all because the object may change.
                //--------------------------------------------------------------
                if (sf) {
                    argCount++; //one up for this
                    U32 targetIP = sf->bytecodeAddress;
                    U32 varCount = sf->localVarCount;

                    // save current ip in curFrame
                    curFrame->mIP = ip;
                    // push new frame with offsets:
                    U32 startIndex = curFrame->mLocalsStartIndex + curFrame->mLocalsCount;
                    U32 localCount = argCount + varCount;
                    callFrame.push_back({targetIP, startIndex, localCount});
                    GarbageCollection::lock();

                    // update curFrame
                    curFrame = &callFrame.back();

                    #ifdef DREIZEHN_DEBUG
                    if (argCount + curFrame->mLocalsStartIndex  >= mLocals.size()) [[unlikely]] {
                        env.PrintRuntimeError("VM Locals Stack Overflow in Script Method.");
                    }
                    #endif

                    // "this" is the last but must be first
                    U32 slot =  curFrame->mLocalsStartIndex;
                    mLocals[slot] = objectValue;

                    for (int i = (int)argCount - 1; i >= 1; i--) {
                        Value param = POP_STACK();
                        U32 slot =  i + curFrame->mLocalsStartIndex;
                        mLocals[slot] = param;
                    }
                    ip = targetIP;
                    DISPATCH();

                }
                //--------------------------------------------------------------

                // did not find a script method next time we skip this
                *sfLoopUpPtr = 1;
            }

            ValueVector evaluatedArgs(argCount);
            for (int i = (int)argCount - 1; i >= 0; i--) {
                evaluatedArgs[i] = POP_STACK();
            }

            Value returnValue = NaNValue;
            bool success = obj->onMethodCall(env, symID, evaluatedArgs, returnValue);
            if (!success) [[unlikely]]{
                THROW_VM_ERROR(ip, OP_CALL_OBJECT_METHOD
                             , "Runtime Error in native function call:"
                             , SymbolTable::getName(symID));
            }
            PUSH_STACK(returnValue);
        }

        DISPATCH();
    }
    // -------------------------------
    handle_OP_PUSHPTR_OBJECT_METHOD : {
        // pull method name id
        U32 symID = ADVANCE_U32();
        U32 argCount = ADVANCE_U32();

        Value objectValue = POP_STACK();
        if (!objectValue.isObjectPointer()) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_SAVE_OBJECT_METHOD, "Object not found:",objectValue.toString());
            PEEK_STACK(0) = NaNValue;
            DISPATCH();
        }
        ValueObject* obj = objectValue.asPointerObject();
        if (!obj) [[unlikely]]{
            THROW_VM_ERROR(ip, OP_SAVE_OBJECT_METHOD, "Object not INVALID:",objectValue.toString());
            PEEK_STACK(0) = NaNValue;
            DISPATCH();
        }

        Value* destPrt = nullptr;
        {
            ValueVector evaluatedArgs(argCount);
            for (int i = (int)argCount - 1; i >= 0; i--) {
                evaluatedArgs[i] = POP_STACK();
            }

            destPrt =  obj->onMethodCallGetAssignPtr(symID, evaluatedArgs);
        }
        if (!destPrt) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_SAVE_OBJECT_METHOD, "Cant find method on object:",objectValue.toString());
            PEEK_STACK(0) = NaNValue;
            DISPATCH();
        }

        PUSH_STACK(destPrt);
        DISPATCH();
    }
    // -----------------
    handle_OP_SAVE_OBJECT_METHOD : {
        // pull method name id
        U32 symID = ADVANCE_U32();
        U32 argCount = ADVANCE_U32();

        Value objectValue = POP_STACK();
        if (!objectValue.isObjectPointer()) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_SAVE_OBJECT_METHOD, "Object not found:",objectValue.toString());
            PEEK_STACK(0) = NaNValue;
            DISPATCH();
        }
        ValueObject* obj = objectValue.asPointerObject();
        if (!obj) {
            THROW_VM_ERROR(ip, OP_SAVE_OBJECT_METHOD, "Object not INVALID:",objectValue.toString());
            PEEK_STACK(0) = NaNValue;
            DISPATCH();
        }

        Value* destPrt = nullptr;
        {
            ValueVector evaluatedArgs(argCount);
            for (int i = (int)argCount - 1; i >= 0; i--) {
                evaluatedArgs[i] = POP_STACK();
            }

            destPrt =  obj->onMethodCallGetAssignPtr(symID, evaluatedArgs);
        }
        if (!destPrt) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_SAVE_OBJECT_METHOD, "Cant find assign enabled method on object:",objectValue.toString());
            PEEK_STACK(0) = NaNValue;
            DISPATCH();
        }

         _set_var_pointer_value(destPrt, PEEK_STACK(0));
        // *destPrt = PEEK_STACK(0);
        DISPATCH();
    }
    // -------------------------------------------------------------------------
    // Array variable
    // -------------------------------------------------------------------------
    TARGET(OP_LOAD_ARRAY) {
        Value indexValue = POP_STACK();
        Value varValue = POP_STACK();

        const Value* resultPtr = nullptr;
        if (indexValue.isNumber()) [[likely]] {
            Value resultValue;
            if (getArrayIsString(varValue,indexValue.getUInt(),resultValue)) [[unlikely]] {
                PUSH_STACK(resultValue);
                DISPATCH();
            }

            if (!varValue.isObjectPointer() ) [[unlikely]]{
                THROW_VM_ERROR(ip, OP_LOAD_ARRAY,"Array is not an Object!");
                PUSH_STACK(NaNValue);
                DISPATCH();
            }

             resultPtr = varValue.asPointerObject()->onGetArrayIndexPtr((size_t)indexValue.getUInt());
        } else if (indexValue.isString()) {
            if (!varValue.isObjectPointer() ) [[unlikely]]{
                THROW_VM_ERROR(ip, OP_LOAD_ARRAY,"Array is not an Object!");
                PUSH_STACK(NaNValue);
                DISPATCH();
            }

            resultPtr =varValue.asPointerObject()->onGetArrayByStringSymId(SymbolTable::insert( indexValue.getStringRef()));
        }
        PUSH_STACK(resultPtr ? *resultPtr : NaNValue);
        DISPATCH();
    }
    // ---------------------
    TARGET(OP_LOAD_ARRAY_INDEX) {
        U32 index = ADVANCE_U32();
        Value varValue = POP_STACK();

        Value resultValue;
        if (getArrayIsString(varValue,index,resultValue)) [[unlikely]] {
            PUSH_STACK(resultValue);
            DISPATCH();
        }

        if (!varValue.isObjectPointer() ) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_LOAD_ARRAY,"Array by index is not an Object!");
            PUSH_STACK(NaNValue);
            DISPATCH();
        }
        const Value* resultPtr = nullptr;
        resultPtr = varValue.asPointerObject()->onGetArrayIndexPtr((size_t)index);
        PUSH_STACK(resultPtr ? *resultPtr : NaNValue);
        DISPATCH();
    }
    // ---------------------
    TARGET(OP_LOAD_ARRAY_SYMID) {
        U32 symId = ADVANCE_U32();
        Value varValue = POP_STACK();

        if (!varValue.isObjectPointer()) [[unlikely]]{
            THROW_VM_ERROR(ip, OP_LOAD_ARRAY,"Array by name is not an Object!");
            PUSH_STACK(NaNValue);
            DISPATCH();
        }
        const Value* resultPtr = nullptr;
        ValueObject* obj = varValue.asPointerObject();
        resultPtr = obj->onGetArrayByStringSymId(symId);
        if (resultPtr) [[likely]] {
            PUSH_STACK(*resultPtr);
        } else  {
            PUSH_STACK(NaNValue);
        }
        DISPATCH();
    }
    // ---------------------
    TARGET(OP_PUSHPTR_ARRAY_INDEX) {
        U32 index = ADVANCE_U32();
        Value varValue = POP_STACK();

        if (!varValue.isObjectPointer()) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_PUSHPTR_ARRAY_INDEX,"Array assign by index is not an Object!");
            PUSH_STACK(NaNValue);
            DISPATCH();
        }
        Value* resultPtr = nullptr;
        resultPtr = varValue.asPointerObject()->onGetArrayIndexPtr((size_t)index);
        PUSH_STACK(resultPtr ? resultPtr : NaNValue);
        DISPATCH();
    }
    // ---------------------
    TARGET(OP_PUSHPTR_ARRAY_SYMID) {
        U32 symId = ADVANCE_U32();
        Value varValue = POP_STACK();

        if (!varValue.isObjectPointer()) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_PUSHPTR_ARRAY_SYMID,"Array assign by string is not an Object!");
            PUSH_STACK(NaNValue);
            DISPATCH();
        }
        Value* resultPtr = nullptr;
        resultPtr =varValue.asPointerObject()->onGetArrayByStringSymId(symId);
        PUSH_STACK(resultPtr ? resultPtr : NaNValue);
        DISPATCH();
    }
    // ---------------------
    TARGET(OP_PUSHPTR_ARRAY) {
        Value indexValue = POP_STACK();
        Value varValue = POP_STACK();

        if (!varValue.isObjectPointer()) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_PUSHPTR_ARRAY,"Array assign  is not an Object!");
            PUSH_STACK(NaNValue);
            DISPATCH();
        }
        Value* resultPtr = nullptr;
        if (indexValue.isNumber()) [[likely]] {
            resultPtr = varValue.asPointerObject()->onGetArrayIndexPtr((size_t)indexValue.getUInt());
        } else if (indexValue.isString()) {
            resultPtr =varValue.asPointerObject()->onGetArrayByStringSymId(SymbolTable::insert( indexValue.getStringRef()));
        }
        PUSH_STACK(resultPtr ? resultPtr : NaNValue);
        DISPATCH();
    }
    // ---------------------
    TARGET(OP_SAVE_ARRAY) {
        Value indexValue = POP_STACK();
        Value varValue = POP_STACK();
        Value assignValue = PEEK_STACK(0);

        if (!varValue.isObjectPointer()) {
            THROW_VM_ERROR(ip, OP_SAVE_ARRAY,"Array is not an Object!");
            PEEK_STACK(0) = NaNValue;
            DISPATCH();
        }
        ValueObject* arrPtr = varValue.asPointerObject();

        Value* resultPtr = nullptr;
        if (indexValue.isNumber()) [[likely]] {
            resultPtr = arrPtr->onGetArrayIndexPtr((size_t)indexValue.getUInt());
        } else if (indexValue.isString()) {
            //FIXME SymbolTable insert all the time
            resultPtr = arrPtr->onGetArrayByStringSymId(SymbolTable::insert(indexValue.getStringRef()));
        }
        if (resultPtr) [[likely]]{
            _set_var_pointer_value(resultPtr, assignValue);
            DISPATCH();
        }
        PEEK_STACK(0) = NaNValue;
        DISPATCH();
    }
    // -------------------------------------------------------------------------
    // Local variable
    // -------------------------------------------------------------------------

    TARGET(OP_GET_LOCAL) {
        // frame pointer for call stack
        U32 slot = ADVANCE_U32() + curFrame->mLocalsStartIndex ;
        PUSH_STACK(mLocals[slot]);
        DISPATCH();
    }
    // -------------------------------
    //NOTE NEW
    TARGET(OP_PUSHPRT_LOCAL) {
        U32 slot = ADVANCE_U32() + curFrame->mLocalsStartIndex ;
        PUSH_STACK(&mLocals[slot]);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_SET_LOCAL) {
        U32 idx = curFrame->mLocalsStartIndex;
        U32 slot = ADVANCE_U32() + idx;
        Value* val = nullptr;

        // THIS SHOULD NEVER HAPPEN !!!!!!
        #ifdef DREIZEHN_DEBUG
            if (slot >=  mLocals.size()) {
                THROW_VM_ERROR(ip, OP_SET_LOCAL, "LOCAL SLOT OUT OF BOUNDS!!!!");
            }
        #endif

        val = &mLocals[slot];

        if (idx == 0) {
            // if (val->isObjectPointer()) val->asPointerObject()->setAssigned(false);
            val->Release();
            *val = PEEK_STACK(0);
            // if (val->isObjectPointer()) val->asPointerObject()->setAssigned(true);
            val->Assign();
        } else {
            *val = PEEK_STACK(0);
        }

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_CALL_C_FUNC_VOID) {

        // pull function name id
        U32 symID = ADVANCE_U32();
        U32 ptrPOS = ip;
        void* rawPtr =  advance_ptr(code,ip);
        FunctionMap::CallBack* callPtr = nullptr;
        if (rawPtr) [[likely]] {
            callPtr = static_cast<FunctionMap::CallBack*>(rawPtr);
        } else {
            callPtr = FunctionMap::GetCFunction(symID);
            patch_ptr(code, ptrPOS, callPtr);
        }
        U32 argCount = ADVANCE_U32();

        {
            const size_t numArgs = argCount;
            bool success = false;
            Value returnValue = NaNValue;

            if (numArgs <= 12) [[likely]] {
                Value evaluatedArgsStack[12];
                for (int i = (int)numArgs - 1; i >= 0; i--) {
                    evaluatedArgsStack[i] = POP_STACK();
                }
                success = (*callPtr)(ValueSpan(evaluatedArgsStack, numArgs), returnValue);
            }
            else {
                ValueVector evaluatedArgs(numArgs);
                for (int i = (int)numArgs - 1; i >= 0; i--) {
                    evaluatedArgs[i] = POP_STACK();
                }
                success = (*callPtr)(evaluatedArgs, returnValue);
            }

            // SILENT !
            // if (!success) [[unlikely]]{
            // THROW_VM_ERROR(ip, OP_CALL_C_FUNCTION, "Runtime Error in native function call\n");
            // }

            // VOID PUSH_STACK(returnValue);
        }

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_CALL_C_FUNCTION) {
        // pull function name id
        U32 symID = ADVANCE_U32();
        U32 ptrPOS = ip;
        void* rawPtr =  advance_ptr(code,ip);
        FunctionMap::CallBack* callPtr = nullptr;
        if (rawPtr) [[likely]] {
            callPtr = static_cast<FunctionMap::CallBack*>(rawPtr);
        } else {
            callPtr = FunctionMap::GetCFunction(symID);
            patch_ptr(code, ptrPOS, callPtr);
        }
        U32 argCount = ADVANCE_U32();

        {
            const size_t numArgs = argCount;
            bool success = false;
            Value returnValue = NaNValue;

            if (numArgs <= 12) [[likely]] {
                Value evaluatedArgsStack[12];
                for (int i = (int)numArgs - 1; i >= 0; i--) {
                    evaluatedArgsStack[i] = POP_STACK();
                }
                success = (*callPtr)(ValueSpan(evaluatedArgsStack, numArgs), returnValue);
            }
            else {
                ValueVector evaluatedArgs(numArgs);
                for (int i = (int)numArgs - 1; i >= 0; i--) {
                    evaluatedArgs[i] = POP_STACK();
                }
                success = (*callPtr)(evaluatedArgs, returnValue);
            }

            // SILENT !
            // if (!success) [[unlikely]]{
                // THROW_VM_ERROR(ip, OP_CALL_C_FUNCTION, "Runtime Error in native function call\n");
            // }

            PUSH_STACK(returnValue);
        }

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_CALL_SF_FUNCTION) {
        U32 argCount = ADVANCE_U32();
        U32 symId = ADVANCE_U32();

        FunctionMap::ScriptFunction* sf= FunctionMap::GetScriptFunction(symId);
        if (!sf) [[unlikely]]{
            // Error ?!
            PUSH_STACK(NaNValue);
            DISPATCH();
        }

        U32 targetIP = sf->bytecodeAddress;
        if (targetIP == U32_MAX) [[unlikely]] {
            THROW_VM_ERROR(ip,OP_CALL_SF_FUNCTION, "Invalid function bytecode adress:", SymbolTable::getName( sf->symId) );
            DISPATCH();
        }
        U32 varCount = sf->localVarCount;

        // // U32 targetIP = ADVANCE_U32();
        // // U32 varCount = ADVANCE_U32();

        // save current ip in curFrame
        curFrame->mIP = ip;
        // push new frame with offsets:
        U32 startIndex = curFrame->mLocalsStartIndex + curFrame->mLocalsCount;
        U32 localCount = argCount + varCount;
        callFrame.push_back({targetIP, startIndex, localCount});
        GarbageCollection::lock(); //IMPORTANT
        curFrame = &callFrame.back();

        #ifdef DREIZEHN_DEBUG
        if (argCount + curFrame->mLocalsStartIndex  >= mLocals.size()) [[unlikely]] {
            env.PrintRuntimeError("VM Locals Stack Overflow in Script Function.");
        }
        #endif

        for (int i = (int)argCount - 1; i >= 0; i--) {
            Value param = POP_STACK();
            U32 slot =  i + curFrame->mLocalsStartIndex;
            mLocals[slot] = param;
        }
        //NOTE unused pararms should be NaN!!!!
        ip = targetIP;
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_CALL_LAMBDA_FUNCTION) {
        U32 argCount = ADVANCE_U32();
        Value stackValue = POP_STACK();
        if (!stackValue.isFunctionId()) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_CALL_LAMBDA_FUNCTION, "Invalid lambda variable!!", stackValue.toString());
            DISPATCH();
        }
        U32  funcSymid = stackValue.asFunctionId();
        FunctionMap::ScriptFunction* sf =  FunctionMap::GetScriptFunction(funcSymid);
        if (!sf) [[unlikely]]{
            // Error ?!
            PUSH_STACK(NaNValue);
            DISPATCH();
        }

        // save current ip in curFrame
        curFrame->mIP = ip;
        // push new frame with offsets:
        U32 startIndex = curFrame->mLocalsStartIndex + curFrame->mLocalsCount;
        U32 localCount = argCount + sf->localVarCount;
        U32 targetIP = sf->bytecodeAddress;
        callFrame.push_back({targetIP, startIndex, localCount});
        GarbageCollection::lock(); //IMPORTANT
        curFrame = &callFrame.back();

        #ifdef DREIZEHN_DEBUG
        if (argCount + curFrame->mLocalsStartIndex  >= mLocals.size()) [[unlikely]] {
            env.PrintRuntimeError("VM Locals Stack Overflow in Lambda Script Function.");
        }
        #endif

        for (int i = (int)argCount - 1; i >= 0; i--) {
            Value param = POP_STACK();
            U32 slot =  i + curFrame->mLocalsStartIndex;
            mLocals[slot] = param;
        }
        ip = targetIP;
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_INC_LOCAL) {
        U32 slot = ADVANCE_U32() + curFrame->mLocalsStartIndex;
        S32 inc = ADVANCE_S32();

        Value& val = mLocals[slot];

        if (val.isInt()) [[likely]] {
            PUSH_STACK(val); // ++v return the current value! ++v is this
            val = Value(val.asFastInt() + inc);
            DISPATCH();
        }

        PUSH_STACK(val);
        val = Value(val.getInt() + inc);

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_INC_PTR) {
        S32 inc = ADVANCE_S32();

        Value* varPTR = POP_STACK().asValuePointer();
        if (!varPTR) [[unlikely]] {
            PUSH_STACK(NaNValue);
            THROW_VM_ERROR(ip, OP_INC_PTR, "Invalid variable!!");
            DISPATCH();
        }

        if (varPTR->isInt()) [[likely]] {
            PUSH_STACK(*varPTR);
            *varPTR = Value(varPTR->asFastInt() + inc);
            DISPATCH();
        }

        PUSH_STACK(*varPTR);
        *varPTR = Value(varPTR->getInt() + inc);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_UNARY_INC_LOCAL) {
        U32 slot = ADVANCE_U32() + curFrame->mLocalsStartIndex;
        S32 inc = ADVANCE_S32();

        Value& val = mLocals[slot];

        if (val.isInt()) [[likely]] {
            val = Value(val.asFastInt() + inc);
            PUSH_STACK(val);
            DISPATCH();
        }

        val = Value(val.getInt() + inc);
        PUSH_STACK(val);

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_UNARY_INC_PTR) {
        S32 inc = ADVANCE_S32();

        Value* varPTR = POP_STACK().asValuePointer();
        if (!varPTR) [[unlikely]] {
            PUSH_STACK(NaNValue);
            THROW_VM_ERROR(ip, OP_UNARY_INC_PTR, "Invalid variable!!");
            DISPATCH();
        }

        if (varPTR->isInt()) [[likely]] {
            *varPTR = Value(varPTR->asFastInt() + inc);
            PUSH_STACK(*varPTR);
            DISPATCH();
        }

        *varPTR = Value(varPTR->getInt() + inc);
        PUSH_STACK(*varPTR);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_ADD_LOCAL) {
        U32 slot = ADVANCE_U32() + curFrame->mLocalsStartIndex;
        Value& b = PEEK_STACK(0);
        Value& val = mLocals[slot];

        b = val = doFloatMath<TokenType::Plus>(val,b);

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_ASSIGN_PTR) {
        Value* varPTR = POP_STACK().asValuePointer();
        Value b = PEEK_STACK(0);
        if (!varPTR) [[unlikely]] {
            PUSH_STACK(NaNValue);
            THROW_VM_ERROR(ip, OP_ASSIGN_PTR, "Invalid variable!!");
            DISPATCH();
        }
        *varPTR = b;
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_ADD_PTR) {
        Value b = POP_STACK();
        Value& varVal = PEEK_STACK(0);
        Value* varPTR = varVal.asValuePointer();
        if (!varPTR) [[unlikely]] {
            PUSH_STACK(NaNValue);
            THROW_VM_ERROR(ip, OP_ADD_PTR, "Invalid variable!!");
            DISPATCH();
        }

        varVal = *varPTR = doFloatMath<TokenType::Plus>(*varPTR,b);

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_SUB_LOCAL) {
        U32 slot = ADVANCE_U32() + curFrame->mLocalsStartIndex;
        Value& b = PEEK_STACK(0);
        Value& val = mLocals[slot];

        b = val = doFloatMath<TokenType::Minus>(val,b);

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_SUB_PTR) {
        Value b = POP_STACK();
        Value& varValue = PEEK_STACK(0);
        Value* varPTR = varValue.asValuePointer();
        if (!varPTR) [[unlikely]] {
            PUSH_STACK(NaNValue);
            THROW_VM_ERROR(ip, OP_SUB_PTR, "Invalid variable!!");
            DISPATCH();
        }

        varValue = *varPTR = doFloatMath<TokenType::Minus>(*varPTR,b);

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_MUL_LOCAL) {
        U32 slot = ADVANCE_U32() + curFrame->mLocalsStartIndex;
        Value& b = PEEK_STACK(0);
        Value& val = mLocals[slot];

        b = val = doFloatMath<TokenType::Mul>(val,b);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_MUL_PTR) {
        Value b = POP_STACK();
        Value& varVal = PEEK_STACK(0);
        Value* varPTR = varVal.asValuePointer();
        if (!varPTR) [[unlikely]] {
            PUSH_STACK(NaNValue);
            THROW_VM_ERROR(ip, OP_MUL_PTR, "Invalid variable!!");
            DISPATCH();
        }

        varVal = *varPTR = doFloatMath<TokenType::Mul>(*varPTR,b);

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_DIV_LOCAL) {
        U32 slot = ADVANCE_U32() + curFrame->mLocalsStartIndex;
        Value& b = PEEK_STACK(0);
        Value& val = mLocals[slot];

        b = val = doFloatMath<TokenType::Div>(val,b);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_DIV_PTR) {
        Value b = POP_STACK();
        Value& varVal = PEEK_STACK(0);
        Value* varPTR = varVal.asValuePointer();
        if (!varPTR) [[unlikely]] {
            PUSH_STACK(NaNValue);
            THROW_VM_ERROR(ip, OP_DIV_PTR, "Invalid variable!!");
            DISPATCH();
        }

        varVal = *varPTR  = doFloatMath<TokenType::Div>(*varPTR ,b);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_ADD) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);

        a = doFloatMath<TokenType::Plus>(a,b);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_SUB) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);

        a = doFloatMath<TokenType::Minus>(a,b);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_MUL) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);

        a = doFloatMath<TokenType::Mul>(a,b);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_DIV) {
        Value b = POP_STACK();
        Value& a = PEEK_STACK(0);

        a = doFloatMath<TokenType::Div>(a,b);
        DISPATCH();
    }

    // -------------------------------
    TARGET(OP_NOT) {
        Value& a = PEEK_STACK(0);
        a = doUnAryMath<TokenType::Not>(a);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_BIT_NOT) {
        Value& a = PEEK_STACK(0);
        a = doUnAryMath<TokenType::Tilde>(a);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_FOR_RANGE) {
        U32 exitIP = ADVANCE_U32();
        U32 iterSlot = ADVANCE_U32() + curFrame->mLocalsStartIndex;
        // // get count
        Value countValue = POP_STACK();
        S32 count = countValue.getInt();
        if (count == 0) {
            ip = exitIP;
            DISPATCH();
        }

        PUSH_STACK(Value(count - 1)); // limit
        PUSH_STACK(Value(0));     // current value


        mLocals[iterSlot] = 0;
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_FOR_STEP_INIT) {
        U32 exitIP = ADVANCE_U32();
        U32 incrementCodePos = ADVANCE_U32();
        U32 iterSlot = ADVANCE_U32() + curFrame->mLocalsStartIndex;

        S32 step  = std::abs(POP_STACK().getInt());
        S32 end   = POP_STACK().getInt();
        S32 start = POP_STACK().getInt();

        if (step == 0 || start == end) {
            ip = exitIP;
            DISPATCH();
        }

        S32 increment = (start < end) ? step : -step;

        PUSH_STACK(Value(end));
        PUSH_STACK(Value(start));

        mLocals[iterSlot] = start;

        // patch increment
        code[incrementCodePos] = (U32)increment;

        DISPATCH();
    }

    // -------------------------------
    TARGET(OP_LOOP_INCREMENT_JUMP) {
        U32 iterSlot = ADVANCE_U32() + curFrame->mLocalsStartIndex; // variable
        U32 targetIP = ADVANCE_U32(); // body start
        S32 increment = ADVANCE_S32(); // increment

        S32 current = PEEK_STACK(0).asInt();
        S32 limit   = PEEK_STACK(1).asInt();

        current += increment;
        bool loopContinues = (increment > 0) ? (current <= limit) : (current >= limit);

        if (loopContinues) {
            PEEK_STACK(0) = Value(current); // set new value to stack
            mLocals[iterSlot] = current;    // update iter var

            ip = targetIP;
        } else {
            (void) POP_STACK(); // pop index
            (void) POP_STACK(); // pop limit
        }
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_FOR_EACH_INIT){
        U32 exitIP = ADVANCE_U32();
        U32 iterSlot = ADVANCE_U32() + curFrame->mLocalsStartIndex;
        Value objectValue = POP_STACK();
        if (!objectValue.isObjectPointer()) {
            THROW_VM_ERROR(ip, OP_FOR_EACH_INIT,"forEach without a object");
            ip = exitIP;
            DISPATCH();
        }
        size_t count = objectValue.asPointerObject()->onGetArraySize();
        if (count == 0) {
            ip = exitIP;
            DISPATCH();
        }

        PUSH_STACK(objectValue); // current object
        PUSH_STACK(Value((S32) count)); // count
        PUSH_STACK(Value(0));    // current iter value

        mLocals[iterSlot] =  *objectValue.asPointerObject()->onGetArrayIndexPtr(0);
        DISPATCH(); //jump to body
    }
    // -------------------------------
    TARGET(OP_FOR_EACH_INCREMENT_JUMP){
        U32 iterSlot = ADVANCE_U32() + curFrame->mLocalsStartIndex; // variable
        U32 targetIP = ADVANCE_U32(); // body start

        S32 currentIter = PEEK_STACK(0).asInt();
        S32 count = PEEK_STACK(1).asInt();
        ValueObject* obj = PEEK_STACK(2).asPointerObject();
        currentIter++;
        if (currentIter < count) {
             PEEK_STACK(0) = Value(currentIter);
             Value* curValue = obj->onGetArrayIndexPtr(currentIter);
             if (curValue) [[likely]] {
                mLocals[iterSlot] =  *curValue;
                ip = targetIP;
            } else {
                _STK -= 3;
                DISPATCH();
            }
        } else {
            _STK -= 3;
            // (void) POP_STACK(); // pop object
            // (void) POP_STACK(); // pop index
            // (void) POP_STACK(); // pop limit
        }
        DISPATCH();
    }

    // -------------------------------
    TARGET(OP_CREATE_KEYVALUE) {
        Value valueVal = POP_STACK();
        Value keyVal = POP_STACK();

        if (!keyVal.isString())  {
            THROW_VM_ERROR(ip, OP_CREATE_KEYVALUE,"KeyValueExpression value must be a string,.");
            PUSH_STACK(NaNValue);
            DISPATCH();
        }

        auto obj = new KeyValueObject(keyVal.getStringRef(), valueVal);

        PUSH_STACK(Value(obj));

        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_CONSTRUCT_VECTOR) {
        U32 argCount = ADVANCE_U32();
        Value arr = ConstructVector(&PEEK_STACK(argCount-1), argCount);
        _STK -= argCount;
        PUSH_STACK(Value(arr));
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_CONSTRUCT_ARRAY) {
        U32 argCount = ADVANCE_U32();
        Value arr = ConstructArray(&PEEK_STACK(argCount-1), argCount);
        _STK -= argCount;
        PUSH_STACK(arr);
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_STR_CONCAT) {
        Value b = POP_STACK();
        Value a = POP_STACK();

        PUSH_STACK(Value::handleStringAdd(a, b));
        DISPATCH();
    }
    // -------------------------------
    // used by print (*foo)
    TARGET(OP_VALUE_PTR_PTR_TO_VALUE_PTR) {
        // get Value pointer to pointer
        if (!PEEK_STACK(0).isValuePointer()) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_VALUE_PTR_PTR_TO_VALUE,"Value is not a pointer");
            PEEK_STACK(0) = NaNValue;
            DISPATCH();
        }
        Value* varPTR = PEEK_STACK(0).asValuePointer();
        if (!varPTR->isValuePointer()) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_VALUE_PTR_PTR_TO_VALUE,"Value from pointer is not a pointer");
            PEEK_STACK(0) = NaNValue;
            DISPATCH();
        }
        // get Value pointer to value ...
        PEEK_STACK(0) = varPTR->asValuePointer();
        DISPATCH();

    }
    // -------------------------------
    // used by print (*foo)
    TARGET(OP_VALUE_PTR_PTR_TO_VALUE) {
        // get Value pointer to pointer
        if (!PEEK_STACK(0).isValuePointer()) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_VALUE_PTR_PTR_TO_VALUE,"Value is not a pointer");
            PEEK_STACK(0) = NaNValue;
            DISPATCH();
        }
        Value* varPTR = PEEK_STACK(0).asValuePointer();
        if (!varPTR->isValuePointer()) [[unlikely]] {
            THROW_VM_ERROR(ip, OP_VALUE_PTR_PTR_TO_VALUE,"Value from pointer is not a pointer");
            PEEK_STACK(0) = NaNValue;
            DISPATCH();
        }
        // get Value pointer to value ...
        PEEK_STACK(0) = *varPTR->asValuePointer();
        DISPATCH();

    }
    // -------------------------------
    TARGET(OP_TUPLE_PROXY) {
        U32 count = ADVANCE_U32();
        Value rightSide = POP_STACK();
        {
            ValueVector pushVec;pushVec.resize(count);
            if (!rightSide.isObjectPointer()) [[unlikely]]{
                pushVec[0] = rightSide;
                for (U32 i = 1; i < count; i++){
                    env.PrintRuntimeWarning("Tuple variable(s) has no assigned value - set to NaN. at index:", std::to_string(i));
                    pushVec[i] = NaNValue;
                }
            } else {
                ValueObject* obj = rightSide.asPointerObject();
                for (size_t i = 0; i < count; i++){
                    const Value* resultPtr = nullptr;
                    resultPtr = obj->onGetArrayIndexPtr(i);
                    pushVec[i] = resultPtr ? *resultPtr : NaNValue;
                }
            }
            VectorValueObject* vecObj = new VectorValueObject;
            vecObj->getElementsRef() = pushVec;
            PUSH_STACK(Value(vecObj));
            for(auto& element: pushVec) {
                PUSH_STACK(element);
            }

        }
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_POP_STACK) {
        (void) POP_STACK();
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_RETURN) {

        if (callFrame.size() <  2) {
            DISPATCH_OPCODE(OP_EXIT);
        }

        Value returnValue = POP_STACK();

        // NOTE WE DO NOT ASSIGN ON LOCALS!
        // if (!Globals::shutDownRUNNING) {
        //     U32 endIdx = curFrame->mLocalsStartIndex + curFrame->mLocalsCount;
        //     for (U32 i = curFrame->mLocalsStartIndex; i < endIdx; ++i) {
        //         auto& loc = mLocals[i];
        //         if (loc.isObjectPointer()) {
        //             loc.asPointerObject()->setAssigned(false);
        //         }
        //     }
        // }

        callFrame.pop_back();
        curFrame = &callFrame.back();

        if (callFrame.size() == 1 ) GarbageCollection::unlock();

        PUSH_STACK(returnValue);

        ip = curFrame->mIP;
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_EXIT) {
        #ifdef DEBUG_TRACE_EXECUTION
        Tools::printf("*** STACK COUNT: %zu\n", STACK_SIZE());
        #endif

        #ifdef DREIZEHN_VM_STATS
        {
            std::vector<std::pair<U32, U32>> sorted_counts;
            sorted_counts.reserve(OP_INVALID);

            for (U32 i = 0; i < OP_INVALID; i++) {
                // Tools::printf("%20s %4u\n", OpCodeInfos[i].name, op_counter[i]);
                sorted_counts.push_back({i, op_counter[i]});
            }
            Tools::printSeparator(100);
            Tools::printf(" --- SORTED ----\n");
            Tools::printSeparator(100);
            std::sort(sorted_counts.begin(), sorted_counts.end(), [](const auto& a, const auto& b) {
                return a.second > b.second;
            });

            Tools::printf( "|OP-Code | count |\n");
            Tools::printf( "| --- | --- |\n");
            for (const auto& item : sorted_counts) {
                U32 idx = item.first;
                U32 count = item.second;
                if (count > 0) Tools::printf("|%s | %u|\n", OpCodeInfos[idx].name, count);
            }
        }
        #endif

        env.assignByteCodeInstance(false);
        return _STK == 0 ? NaNValue : PEEK_STACK(0);
    }
    // -------------------------------
    TARGET(OP_DUP) {
        PUSH_STACK(PEEK_STACK(0));
        DISPATCH();
    }
    // -------------------------------
    TARGET(OP_INVALID) {
        // assert(false && "RUNTIME ERROR IN VM INVALID BYTE CODE!");
        env.assignByteCodeInstance(false);
        return Value();
    }

    #if !defined(COMPUTED_GOTO) || (!defined(__GNUC__) && !defined(__clang__))
    default:
        Tools::errorf("INVALID OPCODE! %u", current_op);
        return NaNValue;
    } // switch
    #endif

    #undef TARGET
    #undef DISPATCH
    #undef DISPATCH_OPCODE

    return NaNValue;
    // Tools::errorf("SHOULD NOT BE HERE !!! Did you forget OP_EXIT?");
} // run

*/


// =============================================================================
void VM::dumpTape(size_t start, size_t end) {
    size_t tapeSize = mChunk.mTape.size();
    if (start >= tapeSize || end <= start) {
        Tools::errorf("TAPE DUMP: out of bounds: %u - %u :: %u\n", (U32)start, (U32)end, (U32)tapeSize);
        return;
    }
    if (end > tapeSize) {
        end = tapeSize;
    }
    const U32* code = mChunk.mTape.data() + start;
    size_t codeSize = end - start;
    disassembleCode(code, codeSize, start);
}
} //namespace
