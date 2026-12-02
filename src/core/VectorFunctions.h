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
#include "core/Value.h"
#include "core/ValueObject.h"
#include "core/FunctionMap.h"
#include "core/GarbageCollection.h"
#include "Environment.h"

namespace DreiZehn {


    inline const int TypeVectorObject =  RegisterUserObjectType("Vector");

    struct VectorValueObject : public ValueObject {
        ValueVector mElements;

        VectorValueObject() : ValueObject(TypeVectorObject) {
             mSupportClone = true;
        }
        ~VectorValueObject() {
            // GarbageCollection: cleanup assigned flags for object members
            if (!Globals::shutDownRUNNING)
            {
                for (auto e: mElements) {
                    // if (e.isPointer())  static_cast<ValueObject*>(e.asPointer())->setAssigned(false);
                    if (e.isObjectPointer())  e.asPointerObject()->setAssigned(false);
                }
            }
            mElements.clear();
        }
        virtual ValueObject* clone() override {
            VectorValueObject* clone = new VectorValueObject();
            ValueObject::cloneBase(clone);
            clone->mElements = this->mElements;
            return clone;
        }

        inline static ValueObjectProperty mPushProp;
        inline static ValueObjectProperty mPopProp;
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

        inline static void RegisterSymbols() {
            static bool mSymbolsLoaded = false;
            if (mSymbolsLoaded) return;
            //  ValueObjectProperty(std::string name,  uint32_t minParams, uint32_t maxParams, std::string help)
            mPushProp  = ValueObjectProperty("push", 1,1, "push a value to the end of the Vector. @param Value", TypeVectorObject);
            mPopProp   = ValueObjectProperty("pop", 0,0,  "pop the last value and return it", TypeVectorObject);
            mSizeProp  = ValueObjectProperty("size", 0,0, "get to size (count)", TypeVectorObject);
            mGetProp   = ValueObjectProperty("get", 1,1,  "get a value at index. @param index", TypeVectorObject);
            mAtProp    = ValueObjectProperty("at", 1,1,   "get a value at index. @param index", TypeVectorObject);
            mSetProp   = ValueObjectProperty("set", 2,2,  "set a value at index. @param index, @param Value", TypeVectorObject);
            mFrontProp   = ValueObjectProperty("front", 0,0,  "get the first value", TypeVectorObject);
            mBackProp   = ValueObjectProperty("back", 0,0,  "get the last value", TypeVectorObject);
            mAppendProp   = ValueObjectProperty("append", 1,256,  "append up to 256 arguments to the end", TypeVectorObject);

            mClearProp   = ValueObjectProperty("clear", 0,0,  "clear the list.", TypeVectorObject);

            mFillProp   = ValueObjectProperty("fill", 2,2,  "fill the vector with n values", TypeVectorObject);

            mMapProp   = ValueObjectProperty("map", 1,1,
                    " (fn(value, [index], [this]): boolean) return a new Vector object with values modified by the lambda function"
                    , TypeVectorObject);

            mFilterProp   = ValueObjectProperty("filter", 1,1,
                    " (fn(value, [index], [this]): boolean) return a new Vector object filtered by the lambda function"
                    , TypeVectorObject);

            mReduceProp   = ValueObjectProperty("reduce", 1,2,
                            "(fn(accumulator, currentValue, [index], [this]): value), initialValue) reduce the list to one value"
                            , TypeVectorObject);

            mFindProp   = ValueObjectProperty("find", 1,1,
                    " (fn(value, [index], [this]): boolean) return the first match Value filtered by the lambda function condition"
                    , TypeVectorObject);

            mSomeProp   = ValueObjectProperty("some", 1,1,
                    " (fn(value, [index], [this]): boolean) return true if some values match the  lambda function condition"
                    , TypeVectorObject);

            mEveryProp   = ValueObjectProperty("every", 1,1,
                    " (fn(value, [index], [this]): boolean) return true if every values match the  lambda function condition"
                    , TypeVectorObject);

            mSymbolsLoaded = true;
        }

        // -------------------------------------------------------------------------
        void Dump() override {
            ValueObject::Dump();
            Tools::printSeparator(40);
            Tools::printf("----- Vector Values -----\n");
            for (auto& value: mElements) {
                Tools::printf("%s ",value.toString().c_str());
            }
            Tools::printf("\n");
        }
        // -------------------------------------------------------------------------
        Value* onMethodCallGetAssignPtr(uint32_t methodNameSymbolId,  ValueSpan args) override{

            if (mAtProp.matchMethod(methodNameSymbolId, args) == 1) {
                if (mElements.size() > args[0].getInt()) {
                    return &mElements.at(args[0].getInt());
                }
                return nullptr;
            }
            else if (mGetProp.matchMethod(methodNameSymbolId, args) == 1 ) {
                if (mElements.size() > args[0].getInt()) {
                    return &mElements.at(args[0].getInt());
                }
                return nullptr;
            }

            return ValueObject::onMethodCallGetAssignPtr(methodNameSymbolId, args);
        }
        // -------------------------------------------------------------------------
        inline size_t onGetArraySize() override{
            return mElements.size();
        }
        inline Value* onGetArrayIndexPtr(size_t arrayIndex) override{
            if (mElements.size() > arrayIndex) {
                return  &mElements.at(arrayIndex);
            }
            Tools::warnf("Vector Object index out of bounds: %zu\n", arrayIndex);
            return nullptr;
        }
        // -------------------------------------------------------------------------
        template<typename Callback>
        void iterateWithLambda( Environment& env, FunctionMap::ScriptFunction* sf
            , size_t startIndex, Callback&& onResult)
        {
            GarbageCollectionLockGuard guard;
            const size_t paramCount = sf->parameterNames.size();
            ValueVector p(paramCount);

            for (size_t i = startIndex; i < mElements.size(); ++i) {
                p[0] = mElements[i];
                if (paramCount > 1) p[1] = Value(static_cast<U32>(i));
                if (paramCount > 2) p[2] = Value(this);

                Value res = FunctionMap::CallScriptFunction(env, sf, p);
                onResult(mElements[i], res, i);
            }
        }

        size_t findFirstMatch( Environment& env, FunctionMap::ScriptFunction* sf, bool targetState)
        {
            GarbageCollectionLockGuard guard;
            const size_t paramCount = sf->parameterNames.size();
            ValueVector p(paramCount);

            for (size_t i = 0; i < mElements.size(); ++i) {
                p[0] = mElements[i];
                if (paramCount > 1) p[1] = Value(static_cast<U32>(i));
                if (paramCount > 2) p[2] = Value(this);

                Value res = FunctionMap::CallScriptFunction(env, sf, p);
                if (res.getBool() == targetState) {
                    return i;
                }
            }
            return mElements.size();
        }

        // -------------------------------------------------------------------------
        inline bool onMethodCall(Environment& env, uint32_t methodId,  ValueSpan args, Value& ret) override {


            if ( methodId == mPushProp.mSymbolId ) {
                if (!mPushProp.ValidateArgs(args)) return false;
                if (args[0].isObjectPointer()) {
                    if (args[0].asPointerObject() == this) {
                        env.PrintRuntimeError("Can NOT add myself to me!");
                        ret = NumberNullValue;
                        return false;
                    }
                    args[0].asPointerObject()->setAssigned(true);
                }
                mElements.push_back(args[0]);
                ret = Value(args[0]);
                return true;
            }
            else if (methodId == mPopProp.mSymbolId) {
                if (!mPopProp.ValidateArgs(args)) return false;
                if (mElements.size() > 0) {
                    ret = Value(mElements.back());
                    if (ret.isObjectPointer()) ret.asPointerObject()->setAssigned(false);
                    mElements.pop_back();
                } else {
                    ret= Value();
                }
                return true;
            }
            else if (methodId == mSizeProp.mSymbolId) {
                if (!mSizeProp.ValidateArgs(args)) return false;
                ret = Value(static_cast<int>(mElements.size()));
                return true;
            }
            else if (methodId == mGetProp.mSymbolId|| methodId == mAtProp.mSymbolId) {
                if (!mGetProp.ValidateArgs(args)) return false;
                if (mElements.size() > args[0].getInt()) {
                    ret = Value(mElements.at(args[0].getInt()));
                }
                return true;
            }
            else if (methodId == mSetProp.mSymbolId)  {
                if (!mSetProp.ValidateArgs(args)) return false;
                // slowdown a bit but need it for GarbageCollection
                Value pre = mElements[args[0].getInt()];
                if (pre.isObjectPointer()) pre.asPointerObject()->setAssigned(false);
                mElements[args[0].getInt()] = args[1];
                ret =  args[1];

                if (ret.isObjectPointer()) {
                    if (ret.asPointerObject() == this) {
                        env.PrintRuntimeError("Can NOT add myself to me!");
                        ret = NumberNullValue;
                        return false;
                    }
                    ret.asPointerObject()->setAssigned(true);
                }
                return true;

            }
            else if (methodId == mFrontProp.mSymbolId) {
                if (!mFrontProp.ValidateArgs(args)) return false;
                ret = Value(mElements.front());
                return true;
            }
            else if (methodId == mBackProp.mSymbolId) {
                if (!mBackProp.ValidateArgs(args)) return false;
                ret = Value(mElements.back());
                return true;
            }
            else if (methodId == mAppendProp.mSymbolId) {
                if (!mAppendProp.ValidateArgs(args)) return false;
                for (auto& arg: args) {
                    this->mElements.push_back(arg);
                }
                ret = Value(1);
                return true;
            }
            else if (methodId == mClearProp.mSymbolId) {
                if (!mClearProp.ValidateArgs(args)) return false;
                this->mElements.clear();
                ret = Value(1);
                return true;
            }
            else if (mFillProp.matchMethod(methodId, args) == 1) {

                // set GarbageCollection lock/unlock
                GarbageCollectionLockGuard guard;

                if (!args[0].isNumber()) {
                    Tools::errorf("Usage ->fill count value");
                    ret = NumberNullValue;
                    return true;
                }
                ValueObject* cloneParent = nullptr;
                if (args[1].isObjectPointer()) {
                    cloneParent = args[1].asPointerObject();
                    if (cloneParent == this) {
                        Tools::errorf("Sorry cant fill myself as a clone\n");
                        ret = NumberNullValue;
                        return true;
                    }
                    if (!cloneParent->mSupportClone) {
                        Tools::errorf("Sorry the object %s does not support cloneing!\n"
                            , cloneParent->mClassName.c_str());
                        ret = NumberNullValue;
                        return true;
                    }
                }

                uint32_t count = args[0].getUInt();

                mElements.clear();
                mElements.reserve(count);
                if (cloneParent != nullptr) {
                    ValueObject* clone = nullptr;
                    for (uint32_t i = 0; i < count; i++){
                        clone = cloneParent->clone();
                        if (!clone) {
                            Tools::errorf("Runtime Error: fill Vector: Cloning of %s failed!"
                                , cloneParent->mClassName.c_str());
                            ret = NumberNullValue;
                            return false;
                        }

                        mElements.push_back(clone);
                        clone->setAssigned(true);
                    }
                } else {
                    for (uint32_t i = 0; i < count; i++){
                        mElements.push_back(args[1]);
                    }
                }

                ret = Value(count);
                return true;
            }
            else if (mMapProp.matchMethod(methodId, args) == 1) {
                FunctionMap::ScriptFunction* sf = nullptr;
                if (!FunctionMap::ValidateLambda(args[0], 1, "Usage: ->map(fn(value, [index], [this]))", sf))[[unlikely]]
                    return false;

                VectorValueObject* result = new VectorValueObject();
                result->mElements.resize(mElements.size());

                iterateWithLambda(env, sf, 0, [&](const Value&, Value& res, size_t i) {
                    if (res.isObjectPointer()) res.asPointerObject()->setAssigned(true);
                    result->mElements[i] = res;
                });

                ret = Value(result);
                return true;
            }
            else if (mFilterProp.matchMethod(methodId, args) == 1 ) {
                FunctionMap::ScriptFunction* sf = nullptr;
                if (!FunctionMap::ValidateLambda(args[0], 1, "Usage: ->filter(fn(value, [index], [this]))", sf))[[unlikely]]
                    return false;

                VectorValueObject* result = new VectorValueObject();
                result->mElements.reserve(mElements.size()); // Vermeidet unnötige Re-Allokationen

                iterateWithLambda(env, sf, 0, [&](const Value& elem, Value& res, size_t) {
                    if (res.getBool()) {
                        if (elem.isObjectPointer()) elem.asPointerObject()->setAssigned(true);
                        result->mElements.push_back(elem);
                    }
                });

                ret = Value(result);
                return true;
            }
            else if (mReduceProp.matchMethod(methodId, args) == 1) {
                FunctionMap::ScriptFunction* sf = nullptr;
                if (!FunctionMap::ValidateLambda(args[0], 2,
                    "Usage: ->reduce(fn(accumulator, currentValue, [index], [this]),[initialValue])", sf)) [[unlikely]]
                    return false;

                Value result;
                size_t startIndex = 0;
                if (args.size() > 1) {
                    result = args[1];
                } else {
                    if (mElements.empty()) [[unlikely]] {
                        ret = NaNValue;
                        return true;
                    }
                    result = mElements[0];
                    startIndex = 1;
                }
                U32 paramCount = sf->parameterNames.size();
                GarbageCollectionLockGuard guard;
                ValueVector p(paramCount);
                for (size_t i = startIndex; i < mElements.size(); i++) {
                    p[0] = result;
                    p[1] = mElements[i];
                    if (paramCount > 2 ) {
                        p[2] = Value(static_cast<U32>(i));
                        if (paramCount > 3) {
                            p[3] = Value(this);
                        }
                    }
                    result  = FunctionMap::CallScriptFunction(env,sf,p);
                }

                ret = result;
                return true;
            }
            else if (mFindProp.matchMethod(methodId, args)== 1) {
                FunctionMap::ScriptFunction* sf = nullptr;
                if (!FunctionMap::ValidateLambda(args[0], 1, "Usage: ->find(fn(value, [index], [this]))", sf)) return false;
                size_t idx = findFirstMatch(env, sf, true);
                ret = (idx < mElements.size()) ? mElements[idx] : NaNValue;
                return true;
            }
            else if (mSomeProp.matchMethod(methodId, args)== 1) {
                FunctionMap::ScriptFunction* sf = nullptr;
                if (!FunctionMap::ValidateLambda(args[0], 1, "Usage: ->some(fn(value, [index], [this]))", sf)) return false;
                ret = Value(findFirstMatch(env, sf, true) < mElements.size());
                return true;
            }
            else if (mEveryProp.matchMethod(methodId, args)== 1) {
                FunctionMap::ScriptFunction* sf = nullptr;
                if (!FunctionMap::ValidateLambda(args[0], 1, "Usage: ->every(fn(value, [index], [this]))", sf)) return false;
                ret = Value(findFirstMatch(env, sf, false) == mElements.size());
                return true;
            }

            return ValueObject::onMethodCall(env, methodId, args, ret);
        }
    };
    // -------------------------------------------------------------------------
    inline void RegisterVectorFunctions(Environment& env) {
        static bool registered = false;
        if (registered) return;
        registered = true;
        // init Methods:
        VectorValueObject::RegisterSymbols();

        using namespace FunctionMap;
        RegisterFunction("Vector::new", [](ValueSpan args, Value& ret) -> bool {
            VectorValueObject* arr = new VectorValueObject();
            ret = Value(arr);

            // add args!
            for (auto& arg: args) {
                if (arg.isObjectPointer()) {
                    arg.asPointerObject()->setAssigned(true);
                }
                arr->mElements.push_back(arg);
            }
            return true;
        }, "Return a new Vector Object. Optional fill with the given values.");
    }

}
