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
#include "Value.h"
#include "templates/ValueTypeTraits.h"

namespace DreiZehn {


    inline const int TypeVectorObject =  RegisterUserObjectType("Vector");

    struct VectorValueObject : public ValueObject {
    private:
        ValueVector mElements;
    public:
        VectorValueObject() : ValueObject(TypeVectorObject) {
             mSupportClone = true;
        }
        ~VectorValueObject();
        // -------------------------------------------------------------------------
        inline size_t elementSize() { return mElements.size();}
        inline const ValueVector& getElements() const { return mElements;}
        inline ValueVector& getElementsRef()  { return mElements;}
        inline void reserveElements(size_t count) { mElements.reserve(count);}


        // push
        VectorValueObject* pushElement(const Value& value);
        Value popElement();
        U32 getSize();
        Value* atElement(U32 index); // same as get
        ValueObject* setElement(U32 index,const Value& value);
        Value* frontElement(); // get the first
        Value shiftElement(); // return the first and remove it
        Value* backElement(); // get the last
        ValueObject* appendElements(TypedRangeArray<Value,1,32> values);
        void clearElements(); // remove all elements

        Value doFill(U32 count,  const Value& fillValue);
        VectorValueObject* doMap(const Value& lambdaValue);
        VectorValueObject* doFilter(const Value& lambdaValue);
        Value doReduce(const Value& lambdaValue, const Value& initialValue = NaNValue);
        Value doFind(const Value& lambdaValue,U32 offset = 0);
        bool doSome(const Value& lambdaValue);
        bool doEvery(const Value& lambdaValue);

        // -------------------------------------------------------------------------
        static void RegisterSymbols();
        std::string toString() override;
        void Dump() override;
        // -------------------------------------------------------------------------
        ValueObject* clone() override;
        // -------------------------------------------------------------------------
        inline size_t onGetArraySize() override;
        inline Value* onGetArrayIndexPtr(size_t arrayIndex) override;
        // -------------------------------------------------------------------------
        // // Value* onMethodCallGetAssignPtr(Environment& env,uint32_t methodNameSymbolId,  ValueSpan args) override;
        // // // bool onMethodCall(Environment& env, uint32_t methodId,  ValueSpan args, Value& ret) override;
        // // // bool onFillMethod(Environment& env, ValueSpan args, Value& ret);



    private:
        // inline static ValueObjectProperty mPushProp;
        // inline static ValueObjectProperty mPopProp;
        // inline static ValueObjectProperty mShiftProp;
        // inline static ValueObjectProperty mSizeProp;
        // inline static ValueObjectProperty mGetProp;
        // inline static ValueObjectProperty mAtProp;
        // inline static ValueObjectProperty mSetProp;
        // inline static ValueObjectProperty mBackProp;
        // inline static ValueObjectProperty mFrontProp;
        // inline static ValueObjectProperty mAppendProp;
        // inline static ValueObjectProperty mClearProp;
        // inline static ValueObjectProperty mFillProp;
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
        size_t findFirstMatch( Environment& env, FunctionMap::ScriptFunction* sf
                , bool targetState, size_t offset = 0);

    };


    // -------------------------------------------------------------------------
    void RegisterVectorFunctions(Environment& env);

}
