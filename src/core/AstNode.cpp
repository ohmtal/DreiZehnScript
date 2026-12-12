//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// AST-Interpreter
//-----------------------------------------------------------------------------
#include <cmath>
#include <span>
#include "Environment.h"
#include "bytecode/CompilerScope.h"
#include "bytecode/VMStructure.h"
#include "core/FunctionMap.h"
#include <string.h>
#include "core/BaseObjects.h"
#include "nativeStruct/NativeStructHandler.h"

#include "core/Token.h"
#include "core/VectorFunctions.h"
#include "core/ValueMathFunc.h"

// // // #ifdef DREIZEHN_NATIV_FIELD_TYPES
// // // #include "core/FieldWriteBackPool.h"
// // // #endif

namespace DreiZehn {


    // -------------------------------------------------------------------------

    // -------------------------------------------------------------------------
    void PrintASTCompileError( Environment& env, const ASTNode* node,  const std::string& p1,
                       const std::string& p2 = "", const std::string& p3 = ""){

        if (!node) return;
        Tools::errorf("Compile Error %s LINE:[%u]\n\tMessage: %s %s %s\n"
            , NodeTypeToString(node->mNodeType)
            , node->mLineNumber
            , p1.c_str()
            , p2.c_str()
            , p3.c_str()
        );
         env.setFatalError(true);
    }

    void PrintAstRuntimeError(Environment& env, const ASTNode* node,  const std::string& p1,
                       const std::string& p2 = "", const std::string& p3 = ""){

        if (!node) return;
        Tools::errorf("Runtime Error %s LINE:[%u]\n\tMessage: %s %s %s\n"
            , NodeTypeToString(node->mNodeType)
            , node->mLineNumber
            , p1.c_str()
            , p2.c_str()
            , p3.c_str()
        );
        env.setFatalError(true);
    }
    void PrintAstRuntimeWarning(Environment& env, const ASTNode* node,  const std::string& p1,
                              const std::string& p2 = "", const std::string& p3 = ""){

        if (!node) return;
        Tools::warnf("Runtime Warning %s LINE:[%u]\n\tMessage: %s %s %s\n"
        , NodeTypeToString(node->mNodeType)
        , node->mLineNumber
        , p1.c_str()
        , p2.c_str()
        , p3.c_str()
        );
    }

    // -------------------------------------------------------------------------
    /* FIXME
    bool Expression::compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        PrintASTCompileError( env, this,"Expression can not compile a Reference.");
        return false;
    }
    bool Expression::compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        PrintASTCompileError( env, this,"Expression has no assign handler.");
        return false;
    }
    */

    // -------------------------------------------------------------------------

    bool opDupOptimize(BytecodeChunk& chunk, const U32 constIdx) {
        // OP_DUP optimize
        if ((chunk.mLastOP == OP_CONST && constIdx == chunk.peek(0)) || chunk.mLastOP == OP_DUP) {
            if (chunk.mLastOP == OP_DUP) {
                U32 reverseOffset = 0;
                while (chunk.peek(reverseOffset) == OP_DUP) reverseOffset++;
                if (chunk.peek(reverseOffset + 1 ) == OP_CONST && chunk.peek(reverseOffset) == constIdx) {
                    chunk.emitOP(OP_DUP);
                    return true;
                }
            } else {
                chunk.emitOP(OP_DUP);
                return true;
            }
        }
        return false;
    }

    // -------------------------------------------------------------------------
    // LiteralExpression :: optimized
    Value LiteralExpression::evaluate(Environment& env) {

        if (mEvaluated) return mEvaluatedValue;
        mEvaluatedValue = Value();

        if (mType == TokenType::NumberLiteral) {
            char* endptr = nullptr;
            bool  haveDot = mRawValue.find('.') != std::string::npos;
            double resDouble = std::strtod(mRawValue.c_str(), &endptr);
            if (mRawValue.empty() || *endptr != '\0') {
                mEvaluatedValue =  NaNValue;
            } else {
                if (haveDot) mEvaluatedValue = Value(resDouble);
                else mEvaluatedValue =  Value((int32_t)resDouble);
            }
        }

        if (mType == TokenType::StringLiteral) {
            mEvaluatedValue = Value(mRawValue);
        }
        mEvaluated = true;
        return mEvaluatedValue;
    }

    /* FIXME
    bool LiteralExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        if (requestType == ValueType::NONE) {
            PrintASTCompileError( env, this,"LiteralExpression without a request!");
            return false;
        }
        uint32_t constIdx = chunk.addConstant(this->evaluate(env));

        // OP_DUP optimize
        if (opDupOptimize(chunk, constIdx)) return true;

        chunk.emitOP(OP_CONST);
        chunk.emit(constIdx);
        return true;
    }
    */
    // -------------------------------------------------------------------------
    // ValueExpression
    // -------------------------------------------------------------------------
    /* FIXME
    bool ValueExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (requestType == ValueType::NONE) {
            PrintASTCompileError( env, this,"ValueExpression without a request!");
            return false;
        }
        uint32_t constIdx = chunk.addConstant(this->evaluate(env));


        // OP_DUP optimize
        if (opDupOptimize(chunk, constIdx)) return true;

        chunk.emitOP(OP_CONST);
        chunk.emit(constIdx);
        return true;
    }
    */
    // -------------------------------------------------------------------------
    // LocalVariableExpression
    // -------------------------------------------------------------------------
    Value LocalVariableExpression::evaluate(Environment& env) {
        return env.getLocal(mVariableRegister);
    }

    bool LocalVariableExpression::evaluateAssign(Environment& env, const Value& newValue) {
        env.saveLocal( mVariableRegister,newValue );
        return true;
    }

    // // // Value* LocalVariableExpression::evaluatePtr(Environment& env) {
    // // //     return &env.getLocal(mVariableRegister);
    // // // }
    /* FIXME
    bool LocalVariableExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        U32 localSlot = scope.insert(mVariableRegister);
        chunk.emitOP(OP_GET_LOCAL);
        chunk.emit(localSlot);
        return true;
    }

    bool LocalVariableExpression::compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (requestType == ValueType::NONE) {
            PrintASTCompileError( env, this,"compile pointer need a request!");
            return false;
        }
        U32 localSlot = scope.insert(mVariableRegister);
        chunk.emitOP(OP_PUSHPRT_LOCAL);
        chunk.emit(localSlot);

        return true;
    }

    bool LocalVariableExpression::compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        // save var
        U32 localSlot = scope.insert(mVariableRegister);
        chunk.emitOP(OP_SET_LOCAL);
        chunk.emit(static_cast<U32>(localSlot));

        if (requestType == ValueType::NONE) {
            chunk.emitOP(OP_POP_STACK);
        }
        return true;
    }
    */
    // -------------------------------------------------------------------------
    // GlobalVariableExpression
    // -------------------------------------------------------------------------
    Value GlobalVariableExpression::evaluate(Environment& env) {
        return env.getGlobal(mVariableRegister);
    }

    bool GlobalVariableExpression::evaluateAssign(Environment& env, const Value& newValue) {
        env.saveGlobal( mVariableRegister,newValue );
        return true;
    }

    // // // Value* GlobalVariableExpression::evaluatePtr(Environment& env) {
    // // //     return &env.getGlobal(mVariableRegister);
    // // // }
    /* FIXME
    bool GlobalVariableExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){

        chunk.emitOP(OP_LOAD_VAR);
        chunk.emit(mVariableRegister);
        // // chunk.emitPointer(nullptr); //space for cache ptr
        return true;
    }

    bool GlobalVariableExpression::compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (requestType == ValueType::NONE) {
            PrintASTCompileError( env, this,"compile pointer need a request!");
            return false;
        }
        chunk.emitOP(OP_PUSHPTR_VAR);
        chunk.emit(mVariableRegister);
        // // chunk.emitPointer(nullptr); //space for cache ptr
        return true;
    }

    bool GlobalVariableExpression::compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        // save var
        chunk.emitOP(OP_SAVE_VAR);
        chunk.emit(mVariableRegister);
        // // chunk.emitPointer(nullptr); //space for cache ptr

        if (requestType == ValueType::NONE) {
            chunk.emitOP(OP_POP_STACK);
        }

        return true;

    }
    */
    // -------------------------------------------------------------------------
    // ArrayVariableExpression
    // -------------------------------------------------------------------------
    Value ArrayVariableExpression::evaluate(Environment& env) {
        if (!mVarExpr || !mIndexExpr ) {
            PrintAstRuntimeError( env, this,"Array Field invalid Variable or index");
            return NaNValue;
        }
        Value varValue = mVarExpr->evaluate(env);
        Value indexValue = mIndexExpr->evaluate(env);
        if (indexValue.isNumber()) {
            size_t index = (size_t)indexValue.getUInt();

            if (varValue.isString()) [[unlikely]] {
                std::string str = varValue.getStringRef();
                if (index >= str.length()) {
                    return EmptyStringValue;
                }
                std::string result(1, static_cast<char>(str[index]));
                return Value(result);
            }

            // only works on objects which support onGetArrayIndexPtr
            if (!varValue.isObjectPointer() ) [[unlikely]] {
                return NaNValue;
            }
            Value* valPtr = varValue.asPointerObject()->onGetArrayIndexPtr(index);
            if (valPtr) return Value(*valPtr);
        } else if (indexValue.isString() && varValue.isObjectPointer()) {
            //FIXME SymbolTable every time .. shouldnt i map the name to index ?
            Value* valPtr = varValue.asPointerObject()->onGetArrayByStringSymId(SymbolTable::insert( indexValue.getStringRef()));
            if (valPtr) return Value(*valPtr);
        }

        return NaNValue;
    }
    // ----------------
    bool ArrayVariableExpression::evaluateAssign(Environment& env, const Value& newValue) {
        if (!mVarExpr || !mIndexExpr ) {
            PrintAstRuntimeError( env, this,"Array Field invalid Variable or index");
            return false;
        }
        Value varValue = mVarExpr->evaluate(env);
        if (!varValue.isObjectPointer() ) {
            return false;
        }

        Value indexValue = mIndexExpr->evaluate(env);
        Value* valPtr = nullptr;
        if (indexValue.isNumber()) {
            valPtr = varValue.asPointerObject()->onGetArrayIndexPtr((size_t)indexValue.getUInt());
        } else if (indexValue.isString()) {
            valPtr = varValue.asPointerObject()->onGetArrayByStringSymId(SymbolTable::insert(indexValue.getStringRef()));
        }
        if (valPtr) {
            *valPtr = newValue;
            return true;
        }
        // only works on objects which support onGetArrayIndexPtr
        return false;
    }
    // ----------------
    // // // Value* ArrayVariableExpression::evaluatePtr(Environment& env) {
    // // //     if (!mVarExpr || !mIndexExpr ) {
    // // //         PrintAstRuntimeError( env, this,"Array Field invalid Variable or index");
    // // //         return nullptr;
    // // //     }
    // // //     Value varValue = mVarExpr->evaluate(env);
    // // //     if (!varValue.isObjectPointer() ) {
    // // //         return nullptr;
    // // //     }
    // // //
    // // //     Value indexValue = mIndexExpr->evaluate(env);
    // // //     if (indexValue.isNumber()) {
    // // //         return varValue.asPointerObject()->onGetArrayIndexPtr((size_t)indexValue.getUInt());
    // // //     } else if (indexValue.isString()) {
    // // //         //FIXME SymbolTable
    // // //         return varValue.asPointerObject()->onGetArrayByStringSymId(SymbolTable::insert(indexValue.getStringRef()));
    // // //     }
    // // //     // only works on objects which support onGetArrayIndexPtr
    // // //     return nullptr;
    // // // }
    // ----------------
    /* FIXME
    bool ArrayVariableExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (!mVarExpr || !mIndexExpr ) {
            PrintASTCompileError( env, this,"Array Field invalid Variable or index");
            return false;
        }
        if (!mVarExpr->compile(env,chunk,scope,ValueType::ANY)) return false;

        if (mIndexExpr->mNodeType == NodeType::LiteralExpression) {
            Value val = mIndexExpr->evaluate(env); //good idea? YES it's literal!
            if (val.isNumber()) {
                chunk.emitOP(OP_LOAD_ARRAY_INDEX);
                chunk.emit(val.getUInt());
            } else if (val.isString()) {
                chunk.emitOP(OP_LOAD_ARRAY_SYMID);
                chunk.emit(SymbolTable::insert( val.getStringRef()) );
            } else {
                PrintASTCompileError( env, this,"Array Field index is NOT a number and NOT a string ?!");
                return false;
            }
        } else {
            if (!mIndexExpr->compile(env,chunk,scope,ValueType::ANY)) return false;
            chunk.emitOP(OP_LOAD_ARRAY);
        }


        if (requestType == ValueType::NONE) chunk.emitOP(OP_POP_STACK);

        return true;
    }
    // ----------------
    bool ArrayVariableExpression::compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (requestType == ValueType::NONE) {
            PrintASTCompileError( env, this,"compile pointer need a request!");
            return false;
        }

        if (!mVarExpr || !mIndexExpr ) {
            PrintASTCompileError( env, this,"Array Field invalid Variable or index");
            return false;
        }
        if (!mVarExpr->compile(env,chunk,scope,ValueType::ANY)) return false;

       if (mIndexExpr->mNodeType == NodeType::LiteralExpression) {
            Value val = mIndexExpr->evaluate(env); //NOTE: good idea ?
            if (val.isNumber()) {
                chunk.emitOP(OP_PUSHPTR_ARRAY_INDEX);
                chunk.emit(val.getUInt());
            } else if (val.isString()) {
                chunk.emitOP(OP_PUSHPTR_ARRAY_SYMID);
                chunk.emit(SymbolTable::insert( val.getStringRef()) );
            } else {
                PrintASTCompileError( env, this,"Array Field index is NOT a number and NOT a string ?!");
                return false;
            }
        } else {
            if (!mIndexExpr->compile(env,chunk,scope,ValueType::ANY)) return false;
            chunk.emitOP(OP_PUSHPTR_ARRAY);
        }

        return true;
    }
    // ----------------
    bool ArrayVariableExpression::compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (!mVarExpr || !mIndexExpr ) {
            PrintASTCompileError( env, this,"Array Field invalid Variable or index");
            return false;
        }
        if (!mVarExpr->compile(env,chunk,scope,ValueType::ANY)) return false;
        if (!mIndexExpr->compile(env,chunk,scope,ValueType::ANY)) return false;

        chunk.emitOP(OP_SAVE_ARRAY);
        if (requestType == ValueType::NONE) chunk.emitOP(OP_POP_STACK);
        return true;
    }
    */
    // -------------------------------------------------------------------------
    // ObjectFieldExpression
    // -------------------------------------------------------------------------
    Value ObjectFieldExpression::evaluate(Environment& env) {

        Value returnValue = NaNValue;

        if (!mVarExpr) {
             PrintAstRuntimeError( env, this,"RunTime Error expression is invalid");
             return returnValue;

        }
        Value varValue = mVarExpr->evaluate(env);


        if (varValue.isAnyNativeStruct()) return NativeStructField_get(varValue,mFieldSymbolId);

        if (!varValue.isObjectPointer()) {
            PrintAstRuntimeError( env, this,"RunTime Error: Object %s not found.",varValue.toString());
            return returnValue;
        }


        ValueObject* obj = varValue.asPointerObject();
        if (obj->onGetField(mFieldSymbolId, returnValue)) {
            return returnValue;
        }
        PrintAstRuntimeError( env, this, "Field not found! Object/Field:", varValue.toString(),SymbolTable::getName(mFieldSymbolId));
        return returnValue;
    }
    // -------
    bool ObjectFieldExpression::evaluateAssign(Environment& env, const Value& newValue) {
        if (!mVarExpr ) {
            PrintAstRuntimeError( env, this, "Field without an variable\n");
            return false;
        }
        Value varValue = mVarExpr->evaluate(env);

        if (varValue.isAnyNativeStruct()) {
            return NativeStructField_set(varValue,mFieldSymbolId,newValue);
        }

        if (!varValue.isObjectPointer()) {
            PrintAstRuntimeError( env, this, "Object not found:",varValue.toString());
            return false;
        }

        ValueObject* obj = varValue.asPointerObject();

        return obj->onSetField(mFieldSymbolId,newValue);

    }
    // -------
// // //     #ifdef DREIZEHN_NATIV_FIELD_TYPES
// // //     Value* ObjectFieldExpression::evaluatePtr(Environment& env) {
// // //         if (!mVarExpr ) {
// // //             PrintAstRuntimeError( env, this, "Field without an variable\n");
// // //             return nullptr;
// // //         }
// // //         Value varValue = mVarExpr->evaluate(env);
// // //
// // //         if (!varValue.isObjectPointer()) {
// // // #ifdef DREIZEHN_NATIV_FIELD_TYPES
// // //             if (varValue.isAnyNativeStruct()) {
// // //                 // NOTE: Native Struct
// // //                 env.mFieldWriteBackPool->flush();
// // //                 Value nativValue = NativeStructField_get(varValue,mFieldSymbolId);
// // //                 return env.mFieldWriteBackPool->allocateNativeStructField(varValue,mFieldSymbolId,nativValue);
// // //             }
// // // #endif
// // //             PrintAstRuntimeError( env, this, "Object not found:",varValue.toString());
// // //             return nullptr;
// // //         }
// // //
// // //         ValueObject* obj = varValue.asPointerObject();
// // //
// // //         // cool speedup
// // //         if (mCachedFieldValue && mCachedObject == obj) {
// // //             return mCachedFieldValue;
// // //         }
// // //
// // //         mCachedFieldValue = nullptr;
// // //         mCachedObject = nullptr;
// // //
// // //         Value* valPtr= obj->onGetFieldPtr(mFieldSymbolId);
// // //         if (!valPtr) {
// // //              env.mFieldWriteBackPool->flush(); //NOTE FLUSH BEFORE READ
// // //             Value currentVal;
// // //             if (obj->onGetField(mFieldSymbolId, currentVal)) {
// // //                 return env.mFieldWriteBackPool->allocate(obj, mFieldSymbolId, currentVal);
// // //             }
// // //             PrintAstRuntimeError( env, this, "Field not found! Object/Field:", varValue.toString(),SymbolTable::getName(mFieldSymbolId));
// // //         }
// // //         else {
// // //             mCachedFieldValue = valPtr;
// // //             mCachedObject = obj;
// // //         }
// // //         return valPtr;
// // //     }
// // //     #else // !DREIZEHN_NATIV_FIELD_TYPES
// // //     Value* ObjectFieldExpression::evaluatePtr(Environment& env) {
// // //         if (!mVarExpr ) {
// // //             PrintAstRuntimeError( env, this, "Field without an variable");
// // //             return nullptr;
// // //         }
// // //         Value varValue = mVarExpr->evaluate(env);
// // //         if (!varValue.isObjectPointer()) {
// // //             PrintAstRuntimeError( env, this, "Object not found:",varValue.toString());
// // //             return nullptr;
// // //         }
// // //
// // //         ValueObject* obj = varValue.asPointerObject();
// // //
// // //         // cool speedup
// // //         if (mCachedFieldValue && mCachedObject == obj) {
// // //             return mCachedFieldValue;
// // //         }
// // //
// // //         mCachedFieldValue = nullptr;
// // //         mCachedObject = nullptr;
// // //
// // //         Value* valPtr= obj->onGetFieldPtr(mFieldSymbolId);
// // //         if (!valPtr) {
// // //             PrintAstRuntimeError( env, this, "Field not found! Object/Field:", varValue.toString(),SymbolTable::getName(mFieldSymbolId));
// // //         }
// // //         else {
// // //             mCachedFieldValue = valPtr;
// // //             mCachedObject = obj;
// // //         }
// // //         return valPtr;
// // //     }
// // //     #endif // DREIZEHN_NATIV_FIELD_TYPES
    // -----------------------
    /* FIXME
    bool ObjectFieldExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (!mVarExpr ) {
            PrintASTCompileError( env, this, "Field without an variable");
            return false;
        }
        // PUSH VAR
        if (!mVarExpr->compile(env,chunk,scope,ValueType::ObjectPointer)) return false;

        chunk.emitOP(OP_LOAD_OBJECT_FIELD);
        // Field symid
        chunk.emit(mFieldSymbolId);
        // SPACE FOR Cached object
        chunk.emitPointer(nullptr);
        // SPACE FOR cached fieldvalue
        chunk.emitPointer(nullptr);

        return true;
    }
    // -----------------------
    bool ObjectFieldExpression::compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
    // // #ifdef DREIZEHN_NATIV_FIELD_TYPES
    // //     return false;
    // // #else // DREIZEHN_NATIV_FIELD_TYPES

        if (!mVarExpr ) {
            PrintASTCompileError( env, this, "Field without an variable");
            return false;
        }
        if (requestType == ValueType::NONE) {
            PrintASTCompileError( env, this,"compile pointer need a request!");
            return false;
        }
        // PUSH VAR
        if (!mVarExpr->compile(env,chunk,scope,ValueType::ObjectPointer)) return false;

        chunk.emitOP(OP_PUSHPTR_OBJECT_FIELD);
        // Field symid
        chunk.emit(mFieldSymbolId);
        // SPACE FOR Cached object
        chunk.emitPointer(nullptr);
        // SPACE FOR cached fieldvalue
        chunk.emitPointer(nullptr);


        return true;
    // // #endif //DREIZEHN_NATIV_FIELD_TYPES
    }
    // -----------------------
    bool ObjectFieldExpression::compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (!mVarExpr ) {
            PrintASTCompileError( env, this, "Field without an variable");
            return false;
        }
        // PUSH VAR
        if (!mVarExpr->compile(env,chunk,scope,ValueType::ObjectPointer)) return false;

        chunk.emitOP(OP_SAVE_OBJECT_FIELD);
        // Field symid
        chunk.emit(mFieldSymbolId);
        // SPACE FOR Cached object
        chunk.emitPointer(nullptr);
        // SPACE FOR cached fieldvalue
        chunk.emitPointer(nullptr);

        if (requestType == ValueType::NONE) {
            chunk.emitOP(OP_POP_STACK);
        }

        return true;
    }
    */
    // -------------------------------------------------------------------------
    // MethodExpression
    // -------------------------------------------------------------------------
    Value MethodExpression::evaluate(Environment& env) {

        if (!mVarExpr) {
            PrintAstRuntimeError( env, this, "Variable Expression is invalid");
            return NaNValue;

        }
        // // // #ifdef DREIZEHN_NATIV_FIELD_TYPES
        // // // env.mFieldWriteBackPool->flush(); //NOTE FLUSH ON METHOD !
        // // // #endif

        Value objectPointer = mVarExpr->evaluate(env);
        if (!objectPointer.isObjectPointer()) {
            PrintAstRuntimeError( env, this, "Object not found:", objectPointer.toString());
            return NaNValue;
        }
        ValueObject* obj = objectPointer.asPointerObject();
        if (!obj) {
            PrintAstRuntimeError( env, this, "Invalid Object:", objectPointer.toString());
            return NaNValue;
        }
        ValueVector evaluatedArgs;
        for (auto& argExpr : mArguments) {
            if (argExpr) evaluatedArgs.push_back(argExpr->evaluate(env));
        }

        Value returnValue = NaNValue;

        obj->onMethodCall(env, mMethodNameSymbolId, evaluatedArgs, returnValue);
        return returnValue;

    }
    // ---------------------
    bool MethodExpression::evaluateAssign(Environment& env, const Value& newValue) {
        Value objectPointer = mVarExpr->evaluate(env);
        if (!objectPointer.isObjectPointer()) {
            PrintAstRuntimeError( env, this, "Object not found:", objectPointer.toString());
            return false;
        }
        ValueObject* obj = objectPointer.asPointerObject();
        if (!obj) {
            PrintAstRuntimeError( env, this, "Object not invalid:", objectPointer.toString());
            return false;
        }
        ValueVector evaluatedArgs;
        for (auto& argExpr : mArguments) {
            if (argExpr) evaluatedArgs.push_back(argExpr->evaluate(env));
        }

        Value* valPtr = obj->onMethodCallGetAssignPtr(mMethodNameSymbolId, evaluatedArgs);
        if (valPtr) {
            *valPtr = newValue;
            return true;
        }
        return false;
    }
    // ---------------------
    // // // Value* MethodExpression::evaluatePtr(Environment& env) {
    // // //     Value objectPointer = mVarExpr->evaluate(env);
    // // //     if (!objectPointer.isObjectPointer()) {
    // // //        PrintAstRuntimeError( env, this, "Object not found:", objectPointer.toString());
    // // //         return nullptr;
    // // //     }
    // // //     ValueObject* obj = objectPointer.asPointerObject();
    // // //     if (!obj) {
    // // //         PrintAstRuntimeError( env, this, "Object not invalid:", objectPointer.toString());
    // // //         return nullptr;
    // // //     }
    // // //     ValueVector evaluatedArgs;
    // // //     for (auto& argExpr : mArguments) {
    // // //         if (argExpr) evaluatedArgs.push_back(argExpr->evaluate(env));
    // // //     }
    // // //
    // // //     return obj->onMethodCallGetAssignPtr(mMethodNameSymbolId, evaluatedArgs);
    // // // }
    // ---------------------
    /* FIXME
    bool MethodExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){

        if (!mVarExpr) {
            PrintASTCompileError( env, this, "No Variable Expression!");
            return false;
        }
        U32 argCount = 0;
        for (auto& argExpr : mArguments) {
            if (argExpr) {
                if (!argExpr->compile(env, chunk, scope, ValueType::ANY)) return false;
                argCount++;
            }
        }
        if (!mVarExpr->compile(env,chunk,scope,ValueType::ObjectPointer)) return false;
        chunk.emitOP(OP_CALL_OBJECT_METHOD);
        chunk.emit(mMethodNameSymbolId);
        chunk.emit(argCount);
        chunk.emit(0); //placeholder when it's a Script method

        if (requestType == ValueType::NONE) chunk.emitOP(OP_POP_STACK);
        return true;
    }
    // ---------------------
    bool MethodExpression::compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (requestType == ValueType::NONE) {
            PrintASTCompileError( env, this,"compile pointer need a request!");
            return false;
        }
        if (!mVarExpr) {
            PrintASTCompileError( env, this, "No Variable Expression!");
            return false;
        }
        U32 argCount = 0;
        for (auto& argExpr : mArguments) {
            if (argExpr) {
                if (!argExpr->compile(env, chunk, scope, ValueType::ANY)) return false;
                argCount++;
            }
        }
        if (!mVarExpr->compile(env,chunk,scope,ValueType::ObjectPointer)) return false;
        chunk.emitOP(OP_PUSHPTR_OBJECT_METHOD);
        chunk.emit(mMethodNameSymbolId);
        chunk.emit(argCount);

        return true;
    }
    // ---------------------
    bool MethodExpression::compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){

        if (!mVarExpr) {
            PrintASTCompileError( env, this, "No Variable Expression!");
            return false;
        }
        U32 argCount = 0;
        for (auto& argExpr : mArguments) {
            if (argExpr) {
                if (!argExpr->compile(env, chunk, scope, ValueType::ANY)) return false;
                argCount++;
            }
        }
        if (!mVarExpr->compile(env,chunk,scope,ValueType::ObjectPointer)) return false;
        chunk.emitOP(OP_SAVE_OBJECT_METHOD);
        chunk.emit(mMethodNameSymbolId);
        chunk.emit(argCount);

        if (requestType == ValueType::NONE) chunk.emitOP(OP_POP_STACK);
        return true;
    }
    */
    // -------------------------------------------------------------------------
    // ListExpression
    // -------------------------------------------------------------------------
    Value ListExpression::evaluate(Environment& env) {

        if (mAllKeyValue) {
            ValueVector evaluatedArgs;
            evaluatedArgs.reserve(mArguments.size());
            for (auto& argExpr : mArguments) {
                if (argExpr) evaluatedArgs.push_back(argExpr->evaluate(env));
            }
            ArrayObject* arr = new ArrayObject(evaluatedArgs);

            return Value(arr);
        } else {
            VectorValueObject* arr = new VectorValueObject();

            // add args!
            arr->reserveElements(mArguments.size());
            for (auto& argExpr: mArguments) {
                if (!argExpr) continue;
                auto arg = argExpr->evaluate(env);
                arr->addElement(arg);
            }

            return Value(arr);
        }


    }
    // --------------------
    /* FIXME
    bool ListExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (requestType == ValueType::NONE) {
            PrintASTCompileError( env, this,"list need a request!");
            return false;
        }
        U32 argCount = 0;
        for (auto& argExpr : mArguments) {
            if (argExpr) {
                if (!argExpr->compile(env, chunk, scope, ValueType::ANY)) return false;
                argCount++;
            }
        }
        if (mAllKeyValue)
            chunk.emitOP(OP_CONSTRUCT_ARRAY);
        else
            chunk.emitOP(OP_CONSTRUCT_VECTOR);

        chunk.emit(argCount);

        return true;
    }
    */
    // -------------------------------------------------------------------------
    // CallExpression
    // -------------------------------------------------------------------------

    Value CallFunc(Environment& env, const FunctionMap::CallBack* cb
    , std::vector<std::unique_ptr<Expression>>& arguments, uint32_t symid) {

        // // // #ifdef DREIZEHN_NATIV_FIELD_TYPES
        // // // env.mFieldWriteBackPool->flush(); //NOTE FLUSH ON USE !
        // // // #endif

        const size_t numArgs = arguments.size();

        if (numArgs <= 12) {
            Value evaluatedArgsStack[12];

            for (size_t i = 0; i < numArgs; ++i) {
                if (arguments[i]) {
                    evaluatedArgsStack[i] = arguments[i]->evaluate(env);
                }
            }
            Value returnValue = NaNValue;
            bool success = (*cb)(ValueSpan(evaluatedArgsStack, numArgs), returnValue);

            if (!success) [[unlikely]] {
                Tools::errorf("Runtime Error in function: %s\n", SymbolTable::getName(symid).c_str());
            }
            return returnValue;
        }
        else {
            ValueVector evaluatedArgs;
            evaluatedArgs.reserve(numArgs);
            for (auto& argExpr : arguments) {
                if (argExpr) evaluatedArgs.push_back(argExpr->evaluate(env));
            }

            Value returnValue = NaNValue;
            bool success = (*cb)(evaluatedArgs, returnValue); // bzw. std::span(evaluatedArgs)

            if (!success) [[unlikely]] {
                Tools::errorf("Runtime Error in function: %s\n", SymbolTable::getName(symid).c_str());
            }
            return returnValue;
        }
    }
    // -------------------------------------------------------------------------
    Value CallScriptFunc(Environment& env, const FunctionMap::ScriptFunction* sf
    , std::vector<std::unique_ptr<Expression>>& arguments) {
        auto& func = *(sf);

        #ifdef DREIZEHN_DEBUG
            // Tools::printf("local count: %u\n",sf->localVarCount);
        #endif

        // -----------------
        // pre fetch arguments
        const size_t numArgs = arguments.size();
        ValueVector evaluatedArgs;
        evaluatedArgs.reserve(numArgs);
        for (auto& argExpr : arguments) {
            if (argExpr) evaluatedArgs.push_back(argExpr->evaluate(env));
        }

        // NOW push the STACK !!!
        env.pushLocalStack(sf->localVarCount);

        for (size_t i = 0; i < evaluatedArgs.size(); ++i) {
            if (i < arguments.size()) {
                env.getLocal(i) = evaluatedArgs[i];
            } else {
                env.getLocal(i) = 0;
            }
        }


        Value functionResult = NaNValue;
        for (auto& statement : func.body) {
            FlowStatus status = env.execute(statement.get(), env);

            if (status.signal == FlowSignal::Return) {
                env.popLocalStack();
                return status.returnValue;
            }
        }
        env.popLocalStack();
        return functionResult;
    }

    // -------------------------------------------------------------------------
    Value CallExpression::evaluate(Environment& env) {

        if (cbCache) return CallFunc(env,cbCache,arguments,mFuncSymbolId);
        if (sfCache) {
            #ifdef DREIZEHN_DEBUG
            // Tools::printf("CallScriptFunc [CACHED] %s:", SymbolTable::getName(mFuncSymbolId).c_str());
            #endif
            return CallScriptFunc(env,sfCache, arguments);
        }

        cbCache = FunctionMap::GetCFunction(mFuncSymbolId);
        if (cbCache) return CallFunc(env,cbCache,arguments,mFuncSymbolId);

        sfCache =  FunctionMap::GetScriptFunction(mFuncSymbolId);
        if (sfCache) {
            #ifdef DREIZEHN_DEBUG
            // Tools::printf("CallScriptFunc %s:", SymbolTable::getName(mFuncSymbolId).c_str());
            #endif
            return CallScriptFunc(env,sfCache, arguments);
        }

        PrintAstRuntimeError( env, this, "Unknown command:", SymbolTable::getName(mFuncSymbolId));
        return NaNValue;

    }
    /* FIXME
    bool CallExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {

        FunctionMap::CallBack* cb = FunctionMap::GetCFunction(mFuncSymbolId);
        if (cb) {
            U32 argCount = 0;
            for (auto& argExpr : arguments) {
                if (argExpr) {
                    if (!argExpr->compile(env, chunk, scope, ValueType::ANY)) return false;
                    argCount++;
                }
            }
            if (requestType == ValueType::NONE) {
                chunk.emitOP(OP_CALL_C_FUNC_VOID);
            } else {
                chunk.emitOP(OP_CALL_C_FUNCTION);
            }
            chunk.emit(mFuncSymbolId);

            chunk.emitPointer(nullptr); //placeholder for cache
            chunk.emit(argCount);


            // if (requestType == ValueType::NONE) {
            //     chunk.emitOP(OP_POP_STACK);
            // }
            return true;
        }
        FunctionMap::ScriptFunction* sf = FunctionMap::GetScriptFunction(mFuncSymbolId);
        if (sf) {
            U32 argCount = 0;
            for (auto& argExpr : arguments) {
                if (argExpr) {
                    if (!argExpr->compile(env, chunk, scope, ValueType::ANY)) return false;
                    argCount++;
                }
            }

            chunk.emitOP(OP_CALL_SF_FUNCTION);

            chunk.emit(argCount);

            // 0.91 back to adress! and back again!
            // chunk.emit(sf->bytecodeAddress);
            // chunk.emit(sf->localVarCount);
            // pointer is shit! chunk.emitPointer(sf);
            chunk.emit(sf->symId);


            if (requestType == ValueType::NONE) {
                chunk.emitOP(OP_POP_STACK);
            }
            return true;
        }



        PrintASTCompileError( env, this, "Unknown command:", SymbolTable::getName(mFuncSymbolId));
        return false;
    }
    */
    // -------------------------------------------------------------------------
    // BinaryOpExpression
    // -------------------------------------------------------------------------
    Value BinaryOpExpression::evaluate(Environment& env) {
        if (!mLeft || !mRight) [[unlikely]] {
            PrintAstRuntimeError( env, this, "left or right is missing.");
            return NaNValue;
        }

        Value a = evaluateFastPath(mLeft.get(),env);
        Value b = evaluateFastPath(mRight.get(),env);


        // TEST >>>>>>>>>>>>>>>
        switch (mOp) {
            case TokenType::Plus: return doFloatMath<TokenType::Plus>(a,b);
            case TokenType::Minus: return doFloatMath<TokenType::Minus>(a,b);
            case TokenType::Mul: return doFloatMath<TokenType::Mul>(a,b);
            case TokenType::Div: return doFloatMath<TokenType::Div>(a,b);
            default:
                return NaNValue;
        }
    }
    // --------
    /* FIXME
    bool BinaryOpExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (requestType == ValueType::NONE) {
                PrintASTCompileError( env, this, "Invalid calculation request set.");
                return false;
        }


        if (!mLeft.get() || !mRight.get()) {
            PrintASTCompileError( env, this, "left or right is missing");
            return false;
        }

        if (!this->mLeft->compile(env,chunk, scope, requestType)) return false;
        if (!this->mRight->compile(env,chunk, scope, requestType)) return false;


        switch (this->mOp) {
            case TokenType::Plus    : chunk.emitOP(OP_ADD); break;
            case TokenType::Minus   : chunk.emitOP(OP_SUB); break;
            case TokenType::Mul     : chunk.emitOP(OP_MUL); break;
            case TokenType::Div     : chunk.emitOP(OP_DIV); break;
            default:
                PrintASTCompileError( env, this, "COMPILE ERROR BinaryOpExpression : unknown TokenType:", std::to_string( (int)this->mOp) );
                return false;
        }
        return true;
    }
    */
    // -------------------------------------------------------------------------
    // BinaryInlineExpression ++ --
    // -------------------------------------------------------------------------
    Value BinaryInlineExpression::evaluate(Environment& env) {
        const Value prevVal = mExpr->evaluate(env);

        // // if (prevVal == NaNValue) [[unlikely]] {
        // //     PrintAstRuntimeError( env, this,"variable is missing or invalid");
        // //     return NaNValue;
        // // }

        if (prevVal.isInt()) [[likely]] {
            S32 val = prevVal.asFastInt();
            if (mOp == TokenType::PlusPlus) {
                val++;
            } else if (mOp == TokenType::MinusMinus) {
                val--;
            }
            mExpr->evaluateAssign(env,Value(val));
            if (mIsUnary) return Value(val);
            else return prevVal;
        }

        if (prevVal.isDouble()) {
            double val = prevVal.asFastDouble();
            if (mOp == TokenType::PlusPlus) {
                val += 1.0;
            } else if (mOp == TokenType::MinusMinus) {
                val -= 1.0;
            }
            mExpr->evaluateAssign(env,Value(val));
            if (mIsUnary) return Value(val);
            else return prevVal;
        }

        PrintAstRuntimeError( env, this,"Invalid type for increment/decrement operator!");
        return NaNValue;
    }
    // // // Value BinaryInlineExpression::evaluate(Environment& env) {
    // // //     Value* valPtr = mExpr->evaluatePtr(env);
    // // //
    // // //     if (!valPtr) [[unlikely]] {
    // // //         PrintAstRuntimeError( env, this,"variable is missing or invalid");
    // // //         return NaNValue;
    // // //     }
    // // //
    // // //     if (valPtr->isInt()) [[likely]] {
    // // //         Value prevVal = *valPtr;
    // // //         S32 val = prevVal.asFastInt();
    // // //         if (mOp == TokenType::PlusPlus) {
    // // //             val++;
    // // //         } else if (mOp == TokenType::MinusMinus) {
    // // //             val--;
    // // //         }
    // // //         *valPtr = Value(val);
    // // //         if (mIsUnary) return *valPtr;
    // // //         else return prevVal;
    // // //     }
    // // //
    // // //     if (valPtr->isDouble()) {
    // // //         Value prevVal = *valPtr;
    // // //         double val = prevVal.asFastDouble();
    // // //         if (mOp == TokenType::PlusPlus) {
    // // //             val += 1.0;
    // // //         } else if (mOp == TokenType::MinusMinus) {
    // // //             val -= 1.0;
    // // //         }
    // // //         *valPtr = Value(val);
    // // //         if (mIsUnary) return *valPtr;
    // // //         else return prevVal;
    // // //     }
    // // //
    // // //     PrintAstRuntimeError( env, this,"Invalid type for increment/decrement operator!");
    // // //     return NaNValue;
    // // // }

    // ---------------------
    /* FIXME
    bool BinaryInlineExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        if (!mExpr) return false;

        S32 inc = (mOp == TokenType::PlusPlus) ? 1 : - 1;


        // 1. i need to know if it's a local
        if (mExpr->mNodeType == NodeType::LocalVariableExpression) {
            LocalVariableExpression* vExpr = static_cast<LocalVariableExpression*>(mExpr.get());
            if (!vExpr) return false;
            S32 localSlot = scope.resolve(vExpr->mVariableRegister);
            if (localSlot < 0 ) {
                // std::string varName = SymbolTable::getName(vExpr->mVariableNameSymbolId);
                PrintASTCompileError( env, this, "Variable not found in local scope. REG:", std::to_string(localSlot).c_str(),  std::to_string(vExpr->mVariableRegister).c_str());
                return true; // do not stop!
            }

            //FIXME  WHAT IS THE DIFFERENCE UNARY OR NORMAL ?!
            if (mIsUnary) chunk.emitOP(OP_UNARY_INC_LOCAL);
            else chunk.emitOP(OP_INC_LOCAL);

            chunk.emit(localSlot);
            chunk.emitS32(inc);

            if (requestType == ValueType::NONE) {
                chunk.emitOP(OP_POP_STACK);
            }
            return true;
        }

        // load var pointer
        if (mExpr->compilePtr(env,chunk,scope,ValueType::ANY)) {
            //FIXME  WHAT IS THE DIFFERENCE UNARY OR NORMAL ?!
            if (mIsUnary) chunk.emitOP(OP_UNARY_INC_PTR);
            else chunk.emitOP(OP_INC_PTR);
            chunk.emitS32(inc);
            if (requestType == ValueType::NONE) {
                chunk.emitOP(OP_POP_STACK);
            }
            return true;
        } else {
            if (!mExpr->compile(env,chunk,scope,ValueType::ANY)) return false;
            chunk.emitOP(OP_PUSH_VALUE);
            chunk.emitValue(Value(inc));
            chunk.emitOP(OP_ADD);
            if (!mExpr->compileAssignment(env,chunk,scope, requestType)){
                PrintASTCompileError(env,this, "Inline Operation (++/--) unable to handle variable type.");
                return false;
            }
            return true;
        }
    }
    */
    // -------------------------------------------------------------------------
    // And Or
    // -------------------------------------------------------------------------
    Value BinaryAndOrExpression::evaluate(Environment& env)  {
        if (!mLeft.get() || !mRight.get()) {
            PrintAstRuntimeError( env, this,"(&& ||) left or right is missing");
            return NaNValue;
        }

        Value a = mLeft->evaluate(env);
        bool l = a.getBool();
        switch (mOp) {
            case TokenType::And: {
                if (!l) return NaNValue;
                Value b = mRight->evaluate(env);
                return Value( l && b.getBool());
            }
            case TokenType::Or: {
                if (l) return Value(1);
                Value b = mRight->evaluate(env);
                return Value( l || b.getBool());
            }
            default: {}
        }

        return NaNValue;

    }
    // -------------------------------
    /* FIXME
    bool BinaryAndOrExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){

        if (!mLeft.get() || !mRight.get()) {
            PrintASTCompileError( env, this,"(&& ||) left or right is missing");
            return false;
        }

        if (!mLeft->compile(env,chunk,scope, ValueType::ANY)) return false;

        if (mOp == TokenType::Or) {
            chunk.emitOP(OP_JUMP_IF_TRUE_NO_POP);
            U32 jumpOffset = chunk.tell();
            chunk.emit(0); //placeholder

            chunk.emitOP(OP_POP_STACK);
            if (!mRight->compile(env,chunk,scope, ValueType::ANY)) return false;
            chunk.patch(jumpOffset, chunk.tell());

        } else { // TokenType::And
            chunk.emitOP(OP_JUMP_IF_FALSE_NO_POP);
            U32 jumpOffset = chunk.tell();
            chunk.emit(0); // placeholder

            chunk.emitOP(OP_POP_STACK);
            if (!mRight->compile(env, chunk, scope, ValueType::ANY)) return false;

            chunk.patch(jumpOffset, chunk.tell());
        }

        if (requestType == ValueType::NONE)
             chunk.emitOP(OP_POP_STACK);

        return true;
    }
    */
    // -------------------------------------------------------------------------
    /* FIXME
    bool BinaryExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (!mLeft.get() || !mRight.get()) {
            PrintASTCompileError( env, this,"left or right is missing");
            return false;
        }

        if (!mLeft->compile(env, chunk, scope, ValueType::ANY)) return false;
        if (!mRight->compile(env, chunk, scope, ValueType::ANY)) return false;

        switch (mOp) {
            case TokenType::Greater:      chunk.emitOP(OP_GREATER); break;
            case TokenType::GreaterEqual: chunk.emitOP(OP_GREATER_EQUAL); break;
            case TokenType::Less:         chunk.emitOP(OP_LESS); break;
            case TokenType::LowerEqual:   chunk.emitOP(OP_LESS_EQUAL); break;
            case TokenType::Equal:        chunk.emitOP(OP_EQUAL); break;
            case TokenType::NotEqual:     chunk.emitOP(OP_NOT_EQUAL); break;

            case TokenType::BitAnd:       chunk.emitOP(OP_BIT_AND); break;
            case TokenType::BitOr:        chunk.emitOP(OP_BIT_OR); break;
            case TokenType::BitXOr:       chunk.emitOP(OP_BIT_XOR); break;
            case TokenType::SHL:          chunk.emitOP(OP_SHL); break;
            case TokenType::SHR:          chunk.emitOP(OP_SHR); break;
            case TokenType::Modulo:       chunk.emitOP(OP_MODULO); break;

            default:
                PrintASTCompileError( env, this,"Unknown binary operator");
                return false;
        }

        if (requestType == ValueType::NONE) {
            chunk.emitOP(OP_POP_STACK);
        }

        return true;
    }
    */
    // -------------------------------------------------------------------------
    // BinaryExpression::evaluate
    // -------------------------------------------------------------------------
    Value BinaryExpression::evaluate(Environment& env)  {
        if (!mLeft.get() || !mRight.get()) {
            PrintAstRuntimeError( env, this,"left or right is missing");
            return NaNValue;
        }

        Value a = evaluateFastPath( mLeft.get(),env);
        Value b = evaluateFastPath( mRight.get(),env);


        switch (mOp) {
            case TokenType::Greater: {
                return doCompare<TokenType::Greater>(a,b);
            }
            case TokenType::GreaterEqual: {
                return doCompare<TokenType::GreaterEqual>(a,b);
            }
            case TokenType::Less:  {
                return doCompare<TokenType::Less>(a,b);
            }
            case TokenType::LowerEqual: {
                return doCompare<TokenType::LowerEqual>(a,b);
            }
            case TokenType::Equal: {

                return doEqual<false>(a, b);
            }
            case TokenType::NotEqual: {
                return doEqual<true>(a, b);
            }

            case TokenType::BitAnd: {
                return doBitwiseOp<TokenType::BitAnd>(a,b);
            }
            case TokenType::BitOr: {
                return doBitwiseOp<TokenType::BitOr>(a,b);
            }
            case TokenType::BitXOr: {
                return doBitwiseOp<TokenType::BitXOr>(a,b);
            }
            case TokenType::SHL: {
                return doBitwiseOp<TokenType::SHL>(a,b);
            }
            case TokenType::SHR: {
                return doBitwiseOp<TokenType::SHR>(a,b);
            }
            case TokenType::Modulo: {
                return doModulo(a,b);
            }
            default: break;
        }
        return NaNValue;
    }
    // -------------------------------------------------------------------------
    // AssignStatement
    // -------------------------------------------------------------------------
    Value AssignStatement::evaluate(Environment& env) {

        const Value pre = mVarExpr->evaluate(env);

        // NOT!
        // if ( pre == NaNValue  ) {
        //     PrintAstRuntimeError( env, this,"Assign variable is missing or invalid");
        //     return NaNValue;
        // }

        Value post = this->mRhs->evaluate(env);
        pre.Release(); post.Assign();

        mVarExpr->evaluateAssign(env,post);

        return post;

    }
    // // // Value AssignStatement::evaluate(Environment& env) {
    // // //
    // // //     Value * valPtr = mVarExpr->evaluatePtr(env);
    // // //
    // // //     if ( !valPtr  ) {
    // // //         PrintAstRuntimeError( env, this,"Assign variable is missing or invalid");
    // // //         return NaNValue;
    // // //     }
    // // //
    // // //     // since i set it with pointer i need to check assignment here !!!!!!
    // // //     Value& pre = *valPtr;
    // // //     Value post = this->mRhs->evaluate(env);
    // // //     // if (pre.isObjectPointer())  pre.asPointerObject()->setAssigned(false);
    // // //     pre.Release();
    // // //     // if (post.isObjectPointer()) post.asPointerObject()->setAssigned(true);
    // // //     post.Assign();
    // // //
    // // //     *valPtr = post;
    // // //
    // // //     return *valPtr;
    // // //
    // // // }
    /* FIXME
    bool AssignStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {

         if (!mVarExpr || !mRhs) [[unlikely]] {
             PrintASTCompileError( env, this,"Assign: variable or right is missing or invalid");
             return false;
         }
        // types must support compileAssignment!
        if (!mRhs->compile(env,chunk,scope,ValueType::ANY)) return false;
        return mVarExpr->compileAssignment(env, chunk, scope, requestType);

    }
    */

    // -------------------------------------------------------------------------
    Value AssignOPStatement::evaluate(Environment& env) {
        if (!mVarExpr) [[unlikely]] {
            PrintAstRuntimeError( env, this,"AssignOP: variable is missing or invalid");
            return NaNValue;
        }
        const Value curValue = mVarExpr->evaluate(env);

        // // if (curValue == NaNValue || !mRhs) [[unlikely]] {
        // //     PrintAstRuntimeError( env, this,"AssignOP: variable or right is missing or invalid");
        // //     return NaNValue;
        // // }

        Value rightHand = mRhs->evaluate(env);
        Value newValue = NaNValue;

        switch (mOp) {
            case TokenType::AssignPlus:  newValue = doFloatMath<TokenType::Plus>(curValue, rightHand); break;
            case TokenType::AssignMinus: newValue = doFloatMath<TokenType::Minus>(curValue, rightHand); break;
            case TokenType::AssignMul:   newValue = doFloatMath<TokenType::Mul>(curValue, rightHand); break;
            case TokenType::AssignDiv:   newValue = doFloatMath<TokenType::Div>(curValue, rightHand); break;
            default:
                return NaNValue;
        }
        if (mVarExpr->evaluateAssign(env,newValue))
            return newValue;
        else
            return NaNValue;

    }

    // // // Value AssignOPStatement::evaluate(Environment& env) {
    // // //     if (!mVarExpr) [[unlikely]] {
    // // //         PrintAstRuntimeError( env, this,"AssignOP: variable is missing or invalid");
    // // //         return NaNValue;
    // // //     }
    // // //     Value* valuePtr = mVarExpr->evaluatePtr(env);
    // // //
    // // //     if (!valuePtr || !mRhs) [[unlikely]] {
    // // //         PrintAstRuntimeError( env, this,"AssignOP: variable or right is missing or invalid");
    // // //         return NaNValue;
    // // //     }
    // // //
    // // //     Value rightHand = mRhs->evaluate(env);
    // // //
    // // //     switch (mOp) {
    // // //         case TokenType::AssignPlus:     return (*valuePtr = doFloatMath<TokenType::Plus>(*valuePtr,rightHand));
    // // //         case TokenType::AssignMinus:    return (*valuePtr = doFloatMath<TokenType::Minus>(*valuePtr,rightHand));
    // // //         case TokenType::AssignMul:      return (*valuePtr = doFloatMath<TokenType::Mul>(*valuePtr,rightHand));
    // // //         case TokenType::AssignDiv:      return (*valuePtr = doFloatMath<TokenType::Div>(*valuePtr,rightHand));
    // // //         default:
    // // //             return NaNValue;
    // // //     }
    // // //
    // // // }

    // ---------------------
    /* FIXME
    bool AssignOPStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){

        if (!mVarExpr || !mRhs) [[unlikely]] {
            PrintASTCompileError( env, this,"AssignOP: variable or right is missing or invalid");
            return false;
        }

        if (mVarExpr->mNodeType == NodeType::LocalVariableExpression) {
            LocalVariableExpression* vExpr = static_cast<LocalVariableExpression*>(mVarExpr.get());
            if (!mRhs->compile(env,chunk,scope,ValueType::ANY)) return false;
            S32 localSlot = scope.resolve(vExpr->mVariableRegister);
            if (localSlot < 0 ) {
                PrintASTCompileError( env, this, "Variable not found in local scope. REG:", std::to_string(localSlot).c_str(),  std::to_string(vExpr->mVariableRegister).c_str());
                return true; // do not stop!
            }

            switch(mOp) {
                case TokenType::AssignPlus:  chunk.emitOP(OP_ADD_LOCAL);  break;
                case TokenType::AssignMinus: chunk.emitOP(OP_SUB_LOCAL);  break;
                case TokenType::AssignMul:   chunk.emitOP(OP_MUL_LOCAL);  break;
                case TokenType::AssignDiv:   chunk.emitOP(OP_DIV_LOCAL);  break;
                default: return false;
            }

            chunk.emit(localSlot);

            if (requestType == ValueType::NONE) {
                chunk.emitOP(OP_POP_STACK);
            }
            return true;
        }

        if (mVarExpr->compilePtr(env,chunk,scope,ValueType::ANY)) {
            if (!mRhs->compile(env,chunk,scope,ValueType::ANY)) return false;

            switch(mOp) {
                case TokenType::AssignPlus:  chunk.emitOP(OP_ADD_PTR);  break;
                case TokenType::AssignMinus: chunk.emitOP(OP_SUB_PTR);  break;
                case TokenType::AssignMul:   chunk.emitOP(OP_MUL_PTR);  break;
                case TokenType::AssignDiv:   chunk.emitOP(OP_DIV_PTR);  break;
                default: return false;
            }

            if (requestType == ValueType::NONE) {
                chunk.emitOP(OP_POP_STACK);
            }
            return true;


        } else {

            if (!mVarExpr->compile(env,chunk,scope,ValueType::ANY)) return false;
            if (!mRhs->compile(env,chunk,scope,ValueType::ANY)) return false;
            switch(mOp) {
                case TokenType::AssignPlus:  chunk.emitOP(OP_ADD);  break;
                case TokenType::AssignMinus: chunk.emitOP(OP_SUB);  break;
                case TokenType::AssignMul:   chunk.emitOP(OP_MUL);  break;
                case TokenType::AssignDiv:   chunk.emitOP(OP_DIV);  break;
                default: return false;
            }


            if (!mVarExpr->compileAssignment(env,chunk,scope, requestType)) return false;
            return true;
        }
    }
    */
    // -------------------------------------------------------------------------
    // BitAssignOPStatement
    // -------------------------------------------------------------------------
    Value BitAssignOPStatement::evaluate(Environment& env) {
        if (!mVarExpr) [[unlikely]] {
            PrintAstRuntimeError( env, this,"BitAssignOP: variable is missing or invalid");
            return NaNValue;
        }

        const Value curValue = mVarExpr->evaluate(env);

        // // if (curValue == NaNValue || !mRhs) [[unlikely]] {
        // //     PrintAstRuntimeError( env, this,"BitAssignOP: variable or right is missing or invalid");
        // //     return NaNValue;
        // // }

        Value rightHand = mRhs->evaluate(env);
        Value newValue = NaNValue;

        switch (mOp) {
            case TokenType::AssignBitOr:   newValue  = doBitwiseOp<TokenType::BitOr>(curValue,rightHand); break;
            case TokenType::AssignBitAnd:  newValue  = doBitwiseOp<TokenType::BitAnd>(curValue,rightHand); break;
            case TokenType::AssignBitXOr:  newValue  = doBitwiseOp<TokenType::BitXOr>(curValue,rightHand); break;
            case TokenType::AssignSHL:     newValue  = doBitwiseOp<TokenType::SHL>(curValue,rightHand); break;
            case TokenType::AssignSHR:     newValue  = doBitwiseOp<TokenType::SHR>(curValue,rightHand); break;
            case TokenType::AssignModulo:  newValue  = doModulo(curValue,rightHand); break;
            default:
                return NaNValue;
        }

        if (mVarExpr->evaluateAssign(env,newValue))
            return newValue;
        else
            return NaNValue;
    }

// // //     Value BitAssignOPStatement::evaluate(Environment& env) {
// // //         if (!mVarExpr) [[unlikely]] {
// // //             PrintAstRuntimeError( env, this,"AssignOP: variable is missing or invalid");
// // //             return NaNValue;
// // //         }
// // //
// // //         Value* valuePtr = mVarExpr->evaluatePtr(env);
// // //
// // //         if (!valuePtr || !mRhs) [[unlikely]] {
// // //             PrintAstRuntimeError( env, this,"AssignOP: variable or right is missing or invalid");
// // //             return NaNValue;
// // //         }
// // //
// // //         Value rightHand = mRhs->evaluate(env);
// // //
// // //         switch (mOp) {
// // //             case TokenType::AssignBitOr:   return (*valuePtr = doBitwiseOp<TokenType::BitOr>(*valuePtr,rightHand));
// // //             case TokenType::AssignBitAnd:  return (*valuePtr = doBitwiseOp<TokenType::BitAnd>(*valuePtr,rightHand));
// // //             case TokenType::AssignBitXOr:  return (*valuePtr = doBitwiseOp<TokenType::BitXOr>(*valuePtr,rightHand));
// // //             case TokenType::AssignSHL:     return (*valuePtr = doBitwiseOp<TokenType::SHL>(*valuePtr,rightHand));
// // //             case TokenType::AssignSHR:     return (*valuePtr = doBitwiseOp<TokenType::SHR>(*valuePtr,rightHand));
// // //             case TokenType::AssignModulo:  return (*valuePtr = doModulo(*valuePtr,rightHand));
// // //             default:
// // //                 return NaNValue;
// // //         }
// // //
// // //     }
    // ---------------------
    /* FIXME
    bool BitAssignOPStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (!mVarExpr || !mRhs) [[unlikely]] {
            PrintASTCompileError( env, this,"AssignOP: variable or right is missing or invalid");
            return false;
        }

        if (!mVarExpr->compile(env,chunk,scope,ValueType::ANY)) return false;
        if (!mRhs->compile(env,chunk,scope,ValueType::ANY)) return false;
        switch(mOp) {
            case TokenType::AssignBitAnd:       chunk.emitOP(OP_BIT_AND); break;
            case TokenType::AssignBitOr:        chunk.emitOP(OP_BIT_OR); break;
            case TokenType::AssignBitXOr:       chunk.emitOP(OP_BIT_XOR); break;
            case TokenType::AssignSHL:          chunk.emitOP(OP_SHL); break;
            case TokenType::AssignSHR:          chunk.emitOP(OP_SHR); break;
            case TokenType::AssignModulo:       chunk.emitOP(OP_MODULO); break;
            default: return false;
        }

        if (!mVarExpr->compileAssignment(env,chunk,scope, requestType)) return false;
        return true;
    }
    */

    // -------------------------------------------------------------------------
    /* FIXME
    bool TernaryExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        if (!mCondition || !mTrueBranch || ! mFalseBranch) {
            PrintASTCompileError( env, this,"TernaryExpression missing condition or true or false branch!");
            return false;
        }

        if (!mCondition->compile(env,chunk,scope,requestType)) return false;
        chunk.emitOP(OP_JUMP_IF_FALSE);
        U32 falseJumpMarker = chunk.tell();
        chunk.emit(0); //placeholder

        // if true we use the true branch
        if (!mTrueBranch->compile(env,chunk,scope,requestType)) return false;
        chunk.emitOP(OP_JUMP);
        U32 endJumpMarker = chunk.tell();
        chunk.emit(0); //placeholder

        chunk.patch(falseJumpMarker, chunk.tell());
        if (!mFalseBranch->compile(env,chunk,scope, ValueType::ANY)) return false;
        chunk.patch(endJumpMarker, chunk.tell());


        return true;
    }
    */
    // -------------------------------------------------------------------------
    // UnaryExpression
    // -------------------------------------------------------------------------
    Value UnaryExpression::evaluate(Environment& env) {
        if (!mExpr) return NaNValue;

        Value v = mExpr->evaluate(env);
        switch(mUnaryOp) {
            case TokenType::Minus: return doUnAryMath<TokenType::Minus>(v);
            case TokenType::Not:   return doUnAryMath<TokenType::Not>(v);
            case TokenType::Tilde: return doUnAryMath<TokenType::Tilde>(v);
            default: return NaNValue;
        }
    }
    // -------------
    /* FIXME
    bool UnaryExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (requestType == ValueType::NONE) {
            PrintASTCompileError( env, this,"UnaryExpression Expression without a request!");
            return false;
        }
        if (!mExpr) return false;
        if (!mExpr->compile(env,chunk,scope,requestType)) return false;
        switch(mUnaryOp) {
            case TokenType::Minus: {
                chunk.emitOP(OP_PUSH_VALUE);
                chunk.emitValue(Value(-1));
                chunk.emitOP(OP_MUL);
                return true;
            }
            case TokenType::Not: {
                chunk.emit(OP_NOT);
                return true;
            }
            case TokenType::Tilde: {
                chunk.emit(OP_BIT_NOT);
                return true;
            }
            default: {
                PrintASTCompileError( env, this,"Unknown UnaryExpression!");
                return false;
            }
        }

        return true;
    }
    */
    // -------------------------------------------------------------------------
    // FLOW STATEMENTS execute
    // -------------------------------------------------------------------------
    FlowStatus ReturnStatement::execute(Environment& env) {
        FlowStatus flowResult = {FlowSignal::Return};
        if (this->mExpression) {
            flowResult.returnValue = this->mExpression->evaluate(env);
        }
        return flowResult;
    };

    /* FIXME
    bool ReturnStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){

        if (this->mExpression) {
            if (!this->mExpression->compile(env, chunk, scope, ValueType::ANY)) return false;
        } else {
            chunk.emitOP(OP_PUSH_VALUE);
            chunk.emitValue(NaNValue);
        }

        chunk.emitOP(OP_RETURN);


        return true;
    }
    */
    // -------------------------------------------------------------------------
    FlowStatus IfStatement::execute(Environment& env){
        Value condVal = this->mCondition->evaluate(env);

        // double condNum = condVal.getDouble();
        // const double EPSILON = 1e-9;
        // bool isTrue = std::abs(condNum) > EPSILON;
        bool isTrue = condVal.getBool();

        if (isTrue) {
            for (auto& childNode : this->mBody) {
                if (!childNode) continue;
                FlowStatus status = env.execute(childNode.get(), env);
                if (status.signal != FlowSignal::None) return status;
            }
        } else {
            if (mElseBranch != nullptr) {
                FlowStatus status  = env.execute(mElseBranch.get(), env);
                 if (status.signal != FlowSignal::None) return status;

            }
        }
        return  FlowStatus (FlowSignal::None);
    }
    // ----------------
    /* FIXME
    bool IfStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        if (!mCondition.get() ) {
            PrintASTCompileError( env, this,"If expression is missing condition or then-branch");
            return false;
        }

        if (!mCondition->compile(env, chunk, scope, ValueType::ANY)) return false;

        chunk.emitOP(OP_JUMP_IF_FALSE);
        U32 jumpToElseOffset = chunk.tell();
        chunk.emit(0);

        for (auto& statement : mBody) {
            if (!statement->compile(env,chunk,scope,ValueType::NONE)) return false;
        }

        if (mElseBranch.get()) {
            chunk.emitOP(OP_JUMP);
            U32 jumpToEndOffset = chunk.tell();
            chunk.emit(0);

            chunk.patch(jumpToElseOffset, chunk.tell());
            if (!mElseBranch->compile(env, chunk, scope, ValueType::NONE)) return false;
            chunk.patch(jumpToEndOffset, chunk.tell());
        }
        else {
            chunk.patch(jumpToElseOffset, chunk.tell());
        }

        return true;
    }
    */
    // -------------------------------------------------------------------------
    // For Range
    // -------------------------------------------------------------------------
    FlowStatus ForRangeStatement::execute(Environment& env){
        if (!this->mCountExpr )[[unlikely]] {
            PrintAstRuntimeError( env, this,"Runtime Error: range need a count border!");
            return FlowStatus (FlowSignal::Error);
        }
        Value countVal = this->mCountExpr->evaluate(env);
        // Environment loopEnv(&env);

        int32_t count = countVal.getInt();
        if (count < 0 ) [[unlikely]]{
            PrintAstRuntimeError( env, this,"Runtime Error: range border must be >= 0 and is:", std::to_string( count ));
            return FlowStatus (FlowSignal::Error);
        }
        // Value* iterValPtr = loopEnv.getVariableFrame()->getVariablePtr(this->mIteratorVarNameSymbolId, true);
        // Value* iterValPtr = env.getVariableFrame()->getVariablePtr(this->mIteratorVarNameSymbolId, true);
        Value* iterValPtr = &env.getLocal(mIteratorRegister);
        for (int i = 0; i < count; i++) {
            *iterValPtr = Value(i);

            for (auto& statement : this->mBody) {
                FlowStatus status = env.execute(statement.get(), env);

                if (status.signal == FlowSignal::Break) {
                    return FlowStatus (FlowSignal::None);
                }
                if (status.signal == FlowSignal::Return) {
                    return status;
                }
                if (status.signal == FlowSignal::Continue) break;
            }
        }
        return  FlowStatus (FlowSignal::None);
    }
    // ------
    /* FIXME
    bool ForRangeStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (!this->mCountExpr ) {
            PrintASTCompileError( env, this,"forRange need a count border");
            return false;
        }
        // add iter values to registers
        U32 iteratorSlot = scope.insert(mIteratorRegister);

        // set the limit (count)
        if (!this->mCountExpr->compile(env,chunk,scope,ValueType::Int)) return false;

        chunk.emitOP(OP_FOR_RANGE);
        U32 exitIPPatch = chunk.tell();
        chunk.emit(0); //exitIP placeholder
        chunk.emit(iteratorSlot);

        U32 bodyStart = chunk.tell();

        LoopInfo loop;
        scope.mLoopStack.push_back(loop);

        for (auto& statement : mBody) {
            if (!statement->compile(env,chunk,scope,ValueType::NONE)) return false;
        }
        U32 continueIP = chunk.tell();

        chunk.emitOP(OP_LOOP_INCREMENT_JUMP);
        chunk.emit(iteratorSlot);
        chunk.emit(bodyStart);
        chunk.emitS32(1); //increment

        U32 loopEndIP = chunk.tell();
        chunk.patch(exitIPPatch, loopEndIP);

        LoopInfo finishedLoop = scope.mLoopStack.back();
        scope.mLoopStack.pop_back();
        for (U32 breakPlaceholder : finishedLoop.breakOffsets) {
            chunk.patch(breakPlaceholder , 2); // we have 2 on the stack
            chunk.patch(breakPlaceholder + 1, loopEndIP);
        }
        for (U32 contPlaceholder : finishedLoop.continueOffsets) {
            chunk.patch(contPlaceholder, continueIP);
        }

        return true;
    }
    */
    // -------------------------------------------------------------------------
    FlowStatus ForStatement::execute(Environment& env){
        if (!this->mStartExpr || !this->mEndExpr ) {
            PrintAstRuntimeError( env, this,"`for` missing borders!");
            return FlowStatus (FlowSignal::Error)  ;
        }
        Value startVal = this->mStartExpr->evaluate(env);
        Value endVal = this->mEndExpr->evaluate(env);

        int start = startVal.getInt();
        int end = endVal.getInt();

        int step = 1;
        if (this->mStepExpr) {
            // step is always positive !!
            Value stepVal = this->mStepExpr->evaluate(env);
            step = std::abs(stepVal.getInt());
        }

        // Environment loopEnv(&env);
        // Value* iterValPtr = loopEnv.getVariableFrame()->getVariablePtr(this->mIteratorVarNameSymbolId, true);
        // Value* iterValPtr = env.getVariableFrame()->getVariablePtr(this->mIteratorVarNameSymbolId, true);
        Value* iterValPtr = &env.getLocal(mIteratorRegister);
        if (start > end ) {
            // for (int i = start; i >= end; --i) {
            for (int i = start; i >= end; i -= step) {
                *iterValPtr = Value(i);

                for (auto& statement : this->mBody) {
                    // FlowStatus status = env.execute(statement.get(), loopEnv);
                    FlowStatus status = env.execute(statement.get(), env);

                    if (status.signal == FlowSignal::Break) {
                        return FlowStatus (FlowSignal::None);
                    }
                    if (status.signal == FlowSignal::Return) {
                        return status;
                    }
                    if (status.signal == FlowSignal::Continue) break;
                }
            }

        } else {
            for (int i = start; i <= end; i += step) {
                *iterValPtr = Value(i);

                for (auto& statement : this->mBody) {
                    FlowStatus status = env.execute(statement.get(), env);
                    // FlowStatus status = env.execute(statement.get(), loopEnv);

                    if (status.signal == FlowSignal::Break) {
                        return FlowStatus (FlowSignal::None);
                    }
                    if (status.signal == FlowSignal::Return) {
                        return status;
                    }
                    if (status.signal == FlowSignal::Continue) break;
                }
            }
        }
        return FlowStatus (FlowSignal::None)  ;
    }
    // ---------------------
    /* FIXME
    bool ForStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (!mStartExpr || !mEndExpr ) {
            PrintASTCompileError( env, this,"For-Loop is missing Start, End or Step expression:");
            return false;
        }

        U32 iteratorSlot = scope.insert(mIteratorRegister);

        // push start, end, increment
        if (!mStartExpr->compile(env, chunk, scope, ValueType::ANY)) return false;
        if (!mEndExpr->compile(env, chunk, scope, ValueType::ANY)) return false;
        if (mStepExpr){

           if (!mStepExpr->compile(env, chunk, scope, ValueType::ANY)) return false;
        } else {
            chunk.emitOP(OP_PUSH_VALUE);
            chunk.emitValue(Value(1));
        }

        chunk.emitOP(OP_FOR_STEP_INIT);
        U32 exitIPPatch = chunk.tell();
        chunk.emit(0); // place holder for loop end
        U32 incrementIPPatch = chunk.tell();
        chunk.emit(0); // incrementIPPatch
        chunk.emit(iteratorSlot);

        LoopInfo loop;
        scope.mLoopStack.push_back(loop);

        U32 bodyStart = chunk.tell();
        for (auto& statement : mBody) {
            if (!statement->compile(env, chunk, scope, ValueType::NONE)) return false;
        }

        U32 continueIP = chunk.tell();

        chunk.emitOP(OP_LOOP_INCREMENT_JUMP);
        chunk.emit(iteratorSlot);
        chunk.emit(bodyStart);
        U32 incrementCodePosPatch = chunk.tell();
        chunk.emitS32(0); // increment - patched at runtime

        // we patch here the increment position for increment
        chunk.patch(incrementIPPatch, incrementCodePosPatch);

        U32 loopEndIP = chunk.tell();
        chunk.patch(exitIPPatch, loopEndIP);


        LoopInfo finishedLoop = scope.mLoopStack.back();
        scope.mLoopStack.pop_back();

        for (U32 breakPlaceholder : finishedLoop.breakOffsets) {
            chunk.patch(breakPlaceholder , 2); // we have 2 on the stack
            chunk.patch(breakPlaceholder + 1 , loopEndIP);
        }
        for (U32 contPlaceholder : finishedLoop.continueOffsets) {
            chunk.patch(contPlaceholder, continueIP);
        }

        return true;
    }
    */
    // -------------------------------------------------------------------------
    FlowStatus WhileStatement::execute(Environment& env){
        // Environment loopEnv(&env);

        auto checkCondition = [&]() -> bool {
            Value condVal = this->mCondition->evaluate(env);
            return (condVal.getBool());
        };

        while (checkCondition()) {
            for (auto& statement : this->mBody) {
                FlowStatus status = env.execute(statement.get(), env);

                if (status.signal == FlowSignal::Break) {
                    return FlowStatus (FlowSignal::None);
                }
                if (status.signal == FlowSignal::Return) {
                    return status;
                }
                if (status.signal == FlowSignal::Continue) break;

            }
        }
        return FlowStatus (FlowSignal::None)  ;
    }

    /* FIXME
    bool WhileStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        if (!mCondition.get()) {
            PrintASTCompileError( env, this,"While loop is missing condition:");
            return false;
        }
        U32 loopStartIP = chunk.tell();
        if (!mCondition->compile(env, chunk, scope, ValueType::ANY)) return false;
        chunk.emitOP(OP_JUMP_IF_FALSE);
        U32 exitIPPatch = chunk.tell();
        chunk.emit(0); // placeholder

        LoopInfo loop;
        scope.mLoopStack.push_back(loop);

        for (auto& statement : mBody) {
            if (!statement->compile(env, chunk, scope, ValueType::NONE)) return false;
        }

        LoopInfo finishedLoop = scope.mLoopStack.back();
        scope.mLoopStack.pop_back();

        chunk.emitOP(OP_JUMP);
        chunk.emit(loopStartIP);

        U32 loopEndIP = chunk.tell();

        chunk.patch(exitIPPatch, loopEndIP);

        for (U32 breakPlaceholder : finishedLoop.breakOffsets) {
            chunk.patch(breakPlaceholder, 0); // we have no extras on the stack
            chunk.patch(breakPlaceholder + 1, loopEndIP);
        }

        for (U32 contPlaceholder : finishedLoop.continueOffsets) {
            chunk.patch(contPlaceholder, loopStartIP);
        }

        return true;
    }
    */


    // -------------------------------------------------------------------------
    FlowStatus ForEachStatement::execute(Environment& env){
        if (!this->mVarExpr ) {
            PrintAstRuntimeError( env, this,"Runtime Error: foreach need a list expression!");
            return FlowStatus (FlowSignal::Error)  ;
        }

        Value varValue = this->mVarExpr->evaluate(env);

        if (!varValue.isObjectPointer()) {
            PrintAstRuntimeError( env, this,"Runtime Error: foreach need a object!");
            return FlowStatus (FlowSignal::Error)  ;
        }
        ValueObject* obj = varValue.asPointerObject();
        size_t count = obj->onGetArraySize();
        if (count == 0) {
            return FlowStatus (FlowSignal::None)  ;
        }

        // // Environment loopEnv(&env);

        if (count < 0 ) {
            PrintAstRuntimeError( env, this,"Runtime Error: range border must be >= 0 and is:", std::to_string( count ));
            return FlowStatus (FlowSignal::Error)  ;
        }

        // Value* iterValPtr = env.getVariableFrame()->getVariablePtr(this->mIteratorVarNameSymbolId, true);

        Value* iterValPtr = &env.getLocal( mIteratorRegister );
        for (size_t itr = 0; itr < count; itr++) {
            Value* curValue = obj->onGetArrayIndexPtr(itr);
            if (!curValue) return FlowStatus(FlowSignal::Error);
            *iterValPtr = *curValue;

            for (auto& statement : this->mBody) {
                // FlowStatus status = env.execute(statement.get(), loopEnv);
                FlowStatus status = env.execute(statement.get(), env);

                if (status.signal == FlowSignal::Break) {
                    if (iterValPtr) *iterValPtr = NaNValue;
                    return FlowStatus (FlowSignal::None);
                }
                if (status.signal == FlowSignal::Return) {
                    if (iterValPtr) *iterValPtr = NaNValue;
                    return status;
                }
                if (status.signal == FlowSignal::Continue) break;

            }
        }
        // cleanup
        if (iterValPtr) *iterValPtr = NaNValue;

        return  FlowStatus (FlowSignal::None)  ;
    }
    // ---------------------
    /* FIXME
    bool ForEachStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (!this->mVarExpr ) {
            PrintASTCompileError( env, this,"forEach need a list expression!");
            return false;
        }
        // add iter values to registers
        U32 iteratorSlot = scope.insert(mIteratorRegister);

        // compile object var expression
        if (!this->mVarExpr->compile(env,chunk,scope,ValueType::Int)) return false;

        chunk.emitOP(OP_FOR_EACH_INIT);
        U32 exitIPPatch = chunk.tell();
        chunk.emit(0); //exitIP placeholder
        chunk.emit(iteratorSlot);

        U32 bodyStart = chunk.tell();

        LoopInfo loop;
        scope.mLoopStack.push_back(loop);

        for (auto& statement : mBody) {
            if (!statement->compile(env,chunk,scope,ValueType::NONE)) return false;
        }
        U32 continueIP = chunk.tell();

        chunk.emitOP(OP_FOR_EACH_INCREMENT_JUMP);
        chunk.emit(iteratorSlot);
        chunk.emit(bodyStart);

        U32 loopEndIP = chunk.tell();
        chunk.patch(exitIPPatch, loopEndIP);

        LoopInfo finishedLoop = scope.mLoopStack.back();
        scope.mLoopStack.pop_back();
        for (U32 breakPlaceholder : finishedLoop.breakOffsets) {
            chunk.patch(breakPlaceholder , 3); // we have 3 on the stack
            chunk.patch(breakPlaceholder + 1, loopEndIP);
        }
        for (U32 contPlaceholder : finishedLoop.continueOffsets) {
            chunk.patch(contPlaceholder, continueIP);
        }

        return true;


    }
    */
    // -------------------------------------------------------------------------
    FlowStatus BlockStatement::execute(Environment& env){
        for (auto& statement : this->mBody) {
            if (!statement) continue;
            FlowStatus status = env.execute(statement.get(), env);
            if (status.signal != FlowSignal::None) return status;
        }
        return FlowStatus (FlowSignal::None) ;
    }
    // ----------------
    /* FIXME
    bool BlockStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        // we fetch the last RESULT
        for (auto& statement : mBody) {
            if (!statement) continue;
            if (!statement->compile(env, chunk, scope, requestType)) return false;
        }
        return true;
    }
    */
    // -------------------------------------------------------------------------
    Value KeyValueExpression::evaluate(Environment& env) {
        if (!mKeyExpr || !mValueExpr) {
            PrintAstRuntimeError( env, this,"KeyValueExpression error key or value missing");
            return NaNValue;
        }
        Value keyVal = mKeyExpr->evaluate(env);
        if (!keyVal.isString())  {
            PrintAstRuntimeError( env, this,"KeyValueExpression value must be a string,.");
            return NaNValue;
        }
        auto obj = new KeyValueObject(keyVal.getStringRef(), mValueExpr->evaluate(env));
        return Value(obj);
    }
    // --------------------
    /* FIXME
    bool KeyValueExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (!mKeyExpr || !mValueExpr) {
            PrintASTCompileError( env, this,"Compile: KeyValueExpression error key or value missing");
            return false;
        }
        if (!mKeyExpr->compile(env,chunk,scope, ValueType::ANY)) return false;
        if (!mValueExpr->compile(env,chunk,scope, ValueType::ANY)) return false;

        chunk.emitOP(OP_CREATE_KEYVALUE);

        if (requestType == ValueType::NONE) {
            chunk.emitOP(OP_POP_STACK);
        }
        return true;
    }
    */
    // -------------------------------------------------------------------------
    // Include
    // -------------------------------------------------------------------------
    FlowStatus IncludeStatement::execute(DreiZehn::Environment& env){
        if (!mNoExecCondition || !mBody) {
            // default is true so i exit here !
            return {FlowSignal::None};
        }

        Value noExecValue = Value(false);
        noExecValue = mNoExecCondition->evaluate(env);
        if (noExecValue.getBool()) return {FlowSignal::None};
        return mBody->execute(env);
    }


    /* FIXME
    bool IncludeStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        if (!mBody) {
            return true;
        }

        U32 jmpOverMarker = 0;
        if (mNoExecCondition) {
            if (!mNoExecCondition->compile(env, chunk, scope, ValueType::Int)) return false;
            chunk.emitOP(OP_JUMP_IF_TRUE);
            jmpOverMarker = chunk.tell();
            chunk.emit(0);
        } else {
            // default noExec is true
            chunk.emitOP(OP_JUMP);
            jmpOverMarker = chunk.tell();
            chunk.emit(0);

        }

        if (!mBody->compile(env, chunk, scope, requestType)) return false;
        chunk.patch(jmpOverMarker, chunk.tell());
        return true;
    }
    */

    // -------------------------------------------------------------------------
    // Break
    // -------------------------------------------------------------------------
    /* FIXME
    bool BreakStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        if (scope.mLoopStack.empty()) {
            PrintASTCompileError( env, this,"Error: 'break' outside of loop context!");
            return false;
        }
        chunk.emitOP(OP_JUMP_CLEAN_STACK);
        U32 breakPlaceholder = chunk.tell();
        chunk.emit(0); // placeholder clean stack count
        chunk.emit(0); // placeholder for jump ip
        scope.mLoopStack.back().breakOffsets.push_back(breakPlaceholder);
        return true;
    }
    // -------------------------------------------------------------------------
    // Continue
    // -------------------------------------------------------------------------
    bool ContinueStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        if (scope.mLoopStack.empty()) {
            PrintASTCompileError( env, this,"Error: 'continue' outside of loop context!");
            return false;
        }

        chunk.emitOP(OP_JUMP);
        U32 continuePlaceholder = chunk.tell();
        chunk.emit(0); // placeholder

        scope.mLoopStack.back().continueOffsets.push_back(continuePlaceholder);

        return true;
    }
    */
    // -------------------------------------------------------------------------
    // StringConcatExpression
    // -------------------------------------------------------------------------
    Value StringConcatExpression::evaluate(Environment& env) {
        if (!mLeft || !mRight) [[unlikely]] {
            PrintAstRuntimeError( env, this,"String Concat (Dot Dot ) but left or right is missing");
            return NaNValue;
        }
        Value left = mLeft->evaluate(env);
        Value right = mRight->evaluate(env);

        return Value::handleStringAdd(left,right);

    }
    // ------------------------
    /* FIXME
    bool StringConcatExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        if (requestType == ValueType::NONE) {
            PrintASTCompileError( env, this,"Concat but no request for it.");
            return false;
        }

        if (!mLeft.get() || !mRight.get()) {
            PrintASTCompileError( env, this,"left or right is missing");
            return false;
        }

        if (!this->mLeft->compile(env,chunk, scope, requestType)) return false;
        if (!this->mRight->compile(env,chunk, scope, requestType)) return false;

        chunk.emitOP(OP_STR_CONCAT);
        return true;
    }
    */
    // -------------------------------------------------------------------------
    // StringConcatAssignExpression
    // -------------------------------------------------------------------------
    Value StringConcatAssignExpression::evaluate(Environment& env) {
        if (!mLeft) [[unlikely]] {
            PrintAstRuntimeError( env, this,"String Concat  but variable is missing");
            return NaNValue;
        }
        const Value curValue = mLeft->evaluate(env);

        // // if (curValue == NaNValue || !mRight) [[unlikely]] {
        // //     PrintAstRuntimeError( env, this,"String Concat (Dot Dot ) but left or right is missing");
        // //     return NaNValue;
        // // }
        Value right = mRight->evaluate(env);

        Value newValue =Value::handleStringAdd(curValue,right);
        if (mLeft->evaluateAssign(env,newValue)) [[likely]] return newValue;
        return NaNValue;

    }
    // // // Value StringConcatAssignExpression::evaluate(Environment& env) {
    // // //     if (!mLeft) [[unlikely]] {
    // // //         PrintAstRuntimeError( env, this,"String Concat  but variable is missing");
    // // //         return NaNValue;
    // // //     }
    // // //     Value* valuePtr = mLeft->evaluatePtr(env);
    // // //
    // // //     if (!valuePtr || !mRight) [[unlikely]] {
    // // //         PrintAstRuntimeError( env, this,"String Concat (Dot Dot ) but left or right is missing");
    // // //         return NaNValue;
    // // //     }
    // // //     Value right = mRight->evaluate(env);
    // // //
    // // //     *valuePtr =Value::handleStringAdd(*valuePtr,right);
    // // //     return *valuePtr;
    // // //
    // // // }
    // ------------------------------
    /* FIXME
    bool StringConcatAssignExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){
        if (!mLeft) [[unlikely]] {
            PrintASTCompileError( env, this,"String Concat  but variable is missing");
            return false;
        }


        if (!mLeft->compile(env,chunk,scope,ValueType::ANY)) return false;
        if (!mRight->compile(env,chunk,scope,ValueType::ANY)) return false;
        chunk.emitOP(OP_STR_CONCAT);


        if (!mLeft->compileAssignment(env,chunk,scope, requestType)) return false;
        return true;

    }
    // --------------------------------------------------------------------------------------------------
    // add functions here !
    // --------------------------------------------------------------------------------------------------

    bool FunctionDefineStartNode::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType){

        FunctionMap::ScriptFunction* sf = FunctionMap::GetScriptFunction(mFnNameSymbolId);

        if (!sf) {
              PrintASTCompileError( env, this,"Function not found:", SymbolTable::getName(mFnNameSymbolId));
              return false;
        }

        if (!VM::CompileScriptFunction(sf,env,chunk,scope)) return false;


        return true;
    }
    */

    // --------------------------------------------------------------------------------------------------
    // SequenceExpression
    // --------------------------------------------------------------------------------------------------

    DreiZehn::Value SequenceExpression::evaluate(Environment& env){
        if (!mLeft || !mRight) [[unlikely]] {
            PrintAstRuntimeError( env, this,"Sequence but left or right is missing");
            return NaNValue;
        }
        mLeft->evaluate(env);
        Value result = mRight->evaluate(env);

        // Tools::printf("DEBUG SequenceExpression RESULT IS: %s\n", result.toString().c_str());

        return result;
    }
    /* FIXME
    bool SequenceExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        if (requestType == ValueType::NONE) {
            PrintASTCompileError( env, this,"Sequence but no request for it.");
            return false;
        }

        if (!mLeft.get() || !mRight.get()) {
            PrintASTCompileError( env, this,"left or right is missing");
            return false;
        }

        if (!this->mLeft->compile(env,chunk, scope, requestType)) return false;
        chunk.emitOP(OP_POP_STACK);
        if (!this->mRight->compile(env,chunk, scope, requestType)) return false;

        return true;
    }
    */
    // --------------------------------------------------------------------------------------------------
    // FnLambdaExpression
    // --------------------------------------------------------------------------------------------------
    Value FnLambdaExpression::evaluate(Environment& env)  {
        Value result = Value(mFnNameSymbolId, TAG_SF_ID);
        return result;
    };
    /* FIXME

    bool FnLambdaExpression::compile(Environment& env, BytecodeChunk& chunk
        , CompilerScope& scope, ValueType requestType)
    {

        if (requestType != ValueType::NONE) {
            FunctionMap::ScriptFunction* sf = FunctionMap::GetScriptFunction(mFnNameSymbolId);

            if (!sf) {
                PrintASTCompileError( env, this,"Lambda Function not found:", SymbolTable::getName(mFnNameSymbolId));
                return false;
            }

            if (!VM::CompileScriptFunction(sf,env,chunk,scope)) return false;


            // finally emit number for assign
            if (requestType != ValueType::NONE) {
                chunk.emitOP(OP_PUSH_VALUE);
                chunk.emitValue(Value(mFnNameSymbolId, TAG_SF_ID));
            }
            return true;
        }
        // should i exit with error ?!
        PrintASTCompileError( env, this,"Lambda Expression but no request!", SymbolTable::getName(mFnNameSymbolId));
        return false;

    };
    */
    // --------------------------------------------------------------------------------------------------
    // LambdaCallExpression
    // --------------------------------------------------------------------------------------------------
    Value LambdaCallExpression::evaluate(Environment& env)  {
        if (!mCallerExpression) [[unlikely]]{
            PrintAstRuntimeError( env, this,"Lambda Expression but no caller.");
            return NaNValue;
        }
        Value caller = mCallerExpression->evaluate(env);
        if (!caller.isFunctionId()) [[unlikely]] {
            PrintAstRuntimeError( env, this,"Caller is not a Lambda function!");
            return NaNValue;
        }
        U32  funcSymid = caller.asFunctionId();

        FunctionMap::ScriptFunction* sf =  FunctionMap::GetScriptFunction(funcSymid);
        if (sf) {
             return CallScriptFunc(env,sf, arguments);
        }

        PrintAstRuntimeError( env, this, "Unknown command:", SymbolTable::getName(funcSymid));
        return NaNValue;

    };
    // ------------------------
    /* FIXME
    bool LambdaCallExpression::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType)  {

        if (!mCallerExpression) {
            PrintAstRuntimeError( env, this,"Lambda Expression but no caller.");
            return false;
        }


        // push Arguments to stack
        U32 argCount = 0;
        for (auto& argExpr : arguments) {
            if (argExpr) {
                if (!argExpr->compile(env, chunk, scope, ValueType::ANY)) return false;
                argCount++;
            }
        }

        // push function id to stack
        if (!mCallerExpression->compile(env,chunk, scope, ValueType::FunctionId)) return false;

        chunk.emitOP(OP_CALL_LAMBDA_FUNCTION);
        chunk.emit(argCount);


        if (requestType == ValueType::NONE) {
            chunk.emitOP(OP_POP_STACK);
        }
        return true;
    };
    */
    // --------------------------------------------------------------------------------------------------
    // TupleAssignStatement
    // --------------------------------------------------------------------------------------------------
    Value TupleAssignStatement::evaluate(Environment& env) {
        if (!mRhs.get()) {
            PrintAstRuntimeError(env,this,"Tuple Assign - Invalid Right Side!");
            return NaNValue;
        }

        const size_t count = mVarExprList.size();
        Value assignValue = this->mRhs->evaluate(env);
        const bool isObject = assignValue.isObjectPointer();
        ValueVector rValueShadowList;
        if (isObject) {
            rValueShadowList.reserve(count);
            for (size_t i = 0; i < count; i++) {
                Value* r = assignValue.asPointerObject()->onGetArrayIndexPtr(i);
                if (!r) {
                    PrintAstRuntimeWarning(env,this,"Tuple variable has no assigned value - set to NaN. at index:", std::to_string(i));
                    rValueShadowList.push_back(NaNValue);
                } else {
                    rValueShadowList.push_back(*r);
                }
            }
        }


        VectorValueObject*  resultObject = new VectorValueObject();
        resultObject->reserveElements(count);

        for (size_t i = 0; i < count; i++)
        {
            Value curVal = mVarExprList[i].get()->evaluate(env);

            // when it's not a object it a single value!
            if (!isObject) {
                if (i == 0) {
                    curVal.Release();
                    curVal = assignValue;
                    mVarExprList[i].get()->evaluateAssign(env,curVal);
                } else {
                    PrintAstRuntimeWarning(env,this,"Tuple variable has no assigned value - set to NaN. at index:", std::to_string(i));
                    curVal.Release();
                    curVal = NaNValue;
                    mVarExprList[i].get()->evaluateAssign(env,curVal);
                }
            } else {
                const Value& rVal= rValueShadowList[i];
                if (rVal != curVal) { // no need to change anything.
                    rVal.Assign();
                    curVal.Release();
                    curVal = rVal;
                    mVarExprList[i].get()->evaluateAssign(env,curVal);
                }
            }
            resultObject->addElement(curVal);
        }

        return Value(resultObject);

    }

    // // // Value TupleAssignStatement::evaluate(Environment& env) {
    // // //     if (!mRhs.get()) {
    // // //         PrintAstRuntimeError(env,this,"Tuple Assign - Invalid Right Side!");
    // // //         return NaNValue;
    // // //     }
    // // //
    // // //     const size_t count = mVarExprList.size();
    // // //     Value assignValue = this->mRhs->evaluate(env);
    // // //     const bool isObject = assignValue.isObjectPointer();
    // // //     ValueVector rValueShadowList;
    // // //     if (isObject) {
    // // //         rValueShadowList.reserve(count);
    // // //         for (size_t i = 0; i < count; i++) {
    // // //             Value* r = assignValue.asPointerObject()->onGetArrayIndexPtr(i);
    // // //             if (!r) {
    // // //                 PrintAstRuntimeWarning(env,this,"Tuple variable has no assigned value - set to NaN. at index:", std::to_string(i));
    // // //                 rValueShadowList.push_back(NaNValue);
    // // //             } else {
    // // //                 rValueShadowList.push_back(*r);
    // // //             }
    // // //         }
    // // //     }
    // // //
    // // //
    // // //     VectorValueObject*  resultObject = new VectorValueObject();
    // // //     resultObject->reserveElements(count);
    // // //
    // // //     std::vector<Value*> leftVariablePointers;
    // // //     leftVariablePointers.reserve(count);
    // // //
    // // //     for (size_t i = 0; i < count; i++)
    // // //     {
    // // //         if (!mVarExprList[i].get()) {
    // // //             PrintAstRuntimeError(env,this,"Invalid Assign Variable!");
    // // //             return NaNValue;
    // // //         }
    // // //         Value* valPtr =  mVarExprList[i].get()->evaluatePtr(env);
    // // //         if ( !valPtr  ) {
    // // //             PrintAstRuntimeError( env, this,"Assign variable is missing or invalid");
    // // //             return NaNValue;
    // // //         }
    // // //         leftVariablePointers.push_back(valPtr);
    // // //     }
    // // //
    // // //     for (size_t i = 0; i < count; i++)
    // // //     {
    // // //         Value& val = *leftVariablePointers[i];
    // // //         // when it's not a object it a single value!
    // // //         if (!isObject) {
    // // //             if (i == 0) {
    // // //                 // if (val.isObjectPointer())  val.asPointerObject()->setAssigned(false);
    // // //                 val.Release();
    // // //                 val = assignValue;
    // // //             } else {
    // // //                 PrintAstRuntimeWarning(env,this,"Tuple variable has no assigned value - set to NaN. at index:", std::to_string(i));
    // // //                 // if (val.isObjectPointer())  val.asPointerObject()->setAssigned(false);
    // // //                 val.Release();
    // // //                 val = NaNValue;
    // // //             }
    // // //         } else {
    // // //                 const Value& rVal= rValueShadowList[i];
    // // //                 if (rVal != val) { // no need to change anything.
    // // //                     // if (rVal.isObjectPointer())  rVal.asPointerObject()->setAssigned(true);
    // // //                     rVal.Assign();
    // // //                     // if (val.isObjectPointer())  val.asPointerObject()->setAssigned(false);
    // // //                     val.Release();
    // // //                     val = rVal;
    // // //                 }
    // // //         }
    // // //         resultObject->addElement(val);
    // // //     }
    // // //
    // // //     return Value(resultObject);
    // // //
    // // // }
    // -------------------------
    /* FIXME
    bool TupleAssignStatement::compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        if (!mRhs.get()) {
            PrintASTCompileError(env,this,"Tuple Assign - Invalid Right Side!");
            return false;
        }
        const size_t count = mVarExprList.size();
        for (size_t i = 0; i < count; i++)
        {
            if (!mVarExprList[i].get()) {
                PrintASTCompileError(env,this,"Invalid Assign Variable!");
                return false;
            }
        }

        if (!mRhs->compile(env,chunk,scope,ValueType::ANY)) {
            PrintASTCompileError(env,this,"Tuple Assign - Failed to compile Right Side!");
            return false;
        }

        chunk.emitOP(OP_TUPLE_PROXY);
        chunk.emit((U32)count);

        for (S64 i = count-1; i >= 0; i--)
        {
            if (!mVarExprList[(size_t)i].get()->compileAssignment(env,chunk,scope,ValueType::NONE)) {
                PrintASTCompileError(env,this,"Tuple Assign - Failed to compile left parameter:", std::to_string(i));
                return false;
            }
        }


        if (requestType == ValueType::NONE) {
            chunk.emitOP(OP_POP_STACK);
        }

        return true;

    }
    */

}
