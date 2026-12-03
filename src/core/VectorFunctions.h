//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Vector - a simple one dimensional Vector

//-----------------------------------------------------------------------------
// GarbageCollection for objects works fine:
// a = Vector.new; b = Vector.new; a->push b; b = 0;debug.garbage
// c = a->back; debug.garbage
//-----------------------------------------------------------------------------
#pragma once

#include <vector>
#include "ValueObject.h"

namespace DreiZehn {


    inline const int TypeVectorObject =  RegisterUserObjectType("Vector");

    struct VectorValueObject : public ValueObject {
        ValueVector mElements;

        VectorValueObject() : ValueObject(TypeVectorObject) {
             mSupportClone = true;
        }
        ~VectorValueObject();
        // -------------------------------------------------------------------------
        static void RegisterSymbols();
        std::string toString() override;
        void Dump() override;
        // -------------------------------------------------------------------------
        ValueObject* clone() override;
        // -------------------------------------------------------------------------
        Value* onMethodCallGetAssignPtr(uint32_t methodNameSymbolId,  ValueSpan args) override;
        inline size_t onGetArraySize() override;
        inline Value* onGetArrayIndexPtr(size_t arrayIndex) override;
        // -------------------------------------------------------------------------
        bool onMethodCall(Environment& env, uint32_t methodId,  ValueSpan args, Value& ret) override;

    private:
        inline static ValueObjectProperty mPushProp;
        inline static ValueObjectProperty mPopProp;
        inline static ValueObjectProperty mShiftProp;
        inline static ValueObjectProperty mSizeProp;
        inline static ValueObjectProperty mGetProp;
        inline static ValueObjectProperty mAtProp;
        inline static ValueObjectProperty mSetProp;
        inline static ValueObjectProperty mBackProp;
        inline static ValueObjectProperty mFrontProp;
        inline static ValueObjectProperty mAppendProp;
        inline static ValueObjectProperty mClearProp;
        inline static ValueObjectProperty mFillProp;
        // Lambda methods:
        inline static ValueObjectProperty mMapProp;
        inline static ValueObjectProperty mFilterProp;
        inline static ValueObjectProperty mReduceProp;
        inline static ValueObjectProperty mFindProp;
        inline static ValueObjectProperty mSomeProp;
        inline static ValueObjectProperty mEveryProp;

        template<typename Callback>
        void iterateWithLambda( Environment& env, FunctionMap::ScriptFunction* sf
            , size_t startIndex, Callback&& onResult);
        size_t findFirstMatch( Environment& env, FunctionMap::ScriptFunction* sf, bool targetState);

    };
    // -------------------------------------------------------------------------
    void RegisterVectorFunctions(Environment& env);

}
