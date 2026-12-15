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
#include <vector>
#include "core/Value.h"
#include "core/ValueObject.h"
#include "core/FunctionMap.h"
#include "core/GarbageCollection.h"
#include "Environment.h"
#include "Globals.h"
#include "core/engineApi.h"

#include "VectorFunctions.h"

namespace DreiZehn {

        // -------------------------------------------------------------------------
        VectorValueObject::~VectorValueObject() {
            // GarbageCollection: cleanup assigned flags for object members
            if (!Globals::shutDownRUNNING)
            {
                for (auto& e: mElements) {
                    // if (e.isObjectPointer())  e.asPointerObject()->setAssigned(false);
                    e.Release();
                }
            }
            mElements.clear();
        }
        // -------------------------------------------------------------------------

        ValueObject* VectorValueObject::clone()  {
            VectorValueObject* clone = new VectorValueObject();
            ValueObject::cloneBase(clone);
            clone->mElements = this->mElements;
            return clone;
        }
        // -------------------------------------------------------------------------
        bool VectorValueObject::pushElement(const Value& value) {
            if (value.isObjectPointer()) {
                if (value.asPointerObject() == this) [[unlikely]] {
                    //silent env.PrintRuntimeError("Can NOT add myself to me!");
                    return false;
                }
            }
            value.Assign();

            mElements.push_back(value);
            return true;
        }
        // -------------------------------------------------------------------------
        Value VectorValueObject::popElement() {
            if (mElements.size() ==  0) return NaNValue;
            Value ret;
            ret = Value(mElements.back());
            ret.Release();
            mElements.pop_back();
            return ret;
        }
        // -------------------------------------------------------------------------
        U32 VectorValueObject::getSize() {
            return (static_cast<U32>(mElements.size()));
        }
        // -------------------------------------------------------------------------
        Value* VectorValueObject::atElement(U32 index) {
            if (index >= mElements.size()) return nullptr;
            return &mElements[index];
        }
        // -------------------------------------------------------------------------
        ValueObject* VectorValueObject::setElement(U32 index,const Value& value) {
            if (index >= mElements.size()) return nullptr;
            mElements[index].Release();
            value.Assign();
            mElements[index] = value;
            return this;
        }
        // -------------------------------------------------------------------------
        Value* VectorValueObject::frontElement() {
            if (mElements.size() == 0) return nullptr;
            return &mElements.front();
        }
        // -------------------------------------------------------------------------
        Value VectorValueObject::shiftElement() {
            if (mElements.size() == 0) return NaNValue;
            Value ret = mElements.front();
            ret.Release();
            mElements.erase(mElements.begin());
            return ret;
        } // return the first and remove it
        // -------------------------------------------------------------------------
        Value* VectorValueObject::backElement() {
            if (mElements.size() == 0) return nullptr;
            return &mElements.back();
        } // get the last
        // -------------------------------------------------------------------------
        ValueObject* VectorValueObject::appendElements(TypedRangeArray<Value,1,32> args) {
            for (const Value& value: args) {
                value.Assign();
                mElements.push_back(value);
            }
            return this;
        } // append one and return this
        // -------------------------------------------------------------------------
        void VectorValueObject::clearElements() {
            for (Value& value: mElements){
                value.Release();
            }
            mElements.clear();
        } // remove all elements

        // -------------------------------------------------------------------------

        void VectorValueObject::RegisterSymbols() {
            static bool mSymbolsLoaded = false;
            if (mSymbolsLoaded) return;
            //  ValueObjectProperty(std::string name,  uint32_t minParams, uint32_t maxParams, std::string help)
            mPushProp  = ValueObjectProperty("push", 1,1, "push a value to the end of the Vector and return the Vector. @param Value", TypeVectorObject);
            mPopProp   = ValueObjectProperty("pop", 0,0,  "pop the last value and return it", TypeVectorObject);
            mSizeProp  = ValueObjectProperty("size", 0,0, "get to size (count)", TypeVectorObject);
            mGetProp   = ValueObjectProperty("get", 1,1,  "get a value at index. @param index", TypeVectorObject);
            mAtProp    = ValueObjectProperty("at", 1,1,   "get a value at index. @param index", TypeVectorObject);
            mSetProp   = ValueObjectProperty("set", 2,2,  "set a value at index. @param index, @param Value and return the Vector if not failed", TypeVectorObject);
            mFrontProp   = ValueObjectProperty("front", 0,0,  "get the first value", TypeVectorObject);
            mShiftProp  = ValueObjectProperty("shift", 0,0,  "get the first value and remove it", TypeVectorObject);

            mBackProp   = ValueObjectProperty("back", 0,0,  "get the last value", TypeVectorObject);
            mAppendProp   = ValueObjectProperty("append", 1,256,  "append up to 256 arguments to the end and return the Vector", TypeVectorObject);

            mClearProp   = ValueObjectProperty("clear", 0,0,  "clear the list. and return the Vector", TypeVectorObject);

            mFillProp   = ValueObjectProperty("fill", 2,2,  "(count, value | fn([index],[this]) )fill the vector with count values and return the vector", TypeVectorObject);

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
        std::string VectorValueObject::toString()
        {
            if (mElements.empty()) return "";

            std::string result = "";
            static std::string blank = " ";
            U32 iter = 0;
            for (auto& value: mElements) {
                if (iter > 0) result += blank;
                result += value.toString().c_str();
                iter++;
            }
            return result;
        }
        // -------------------------------------------------------------------------
        void VectorValueObject::Dump()  {
            ValueObject::Dump();
            Tools::printSeparator(40);
            Tools::printSeparator(40,"Vector Values");
            for (auto& value: mElements) {
                Tools::printf("%s ",value.toString().c_str());
            }
            Tools::printf("\n");
        }
        // -------------------------------------------------------------------------
        Value* VectorValueObject::onMethodCallGetAssignPtr(Environment& env,uint32_t methodNameSymbolId,  ValueSpan args)
        {

            // TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO !
            if (const auto* prop = FindUserObjectProperty(TypeVectorObject, methodNameSymbolId)) {
                if (prop->mAssignCallback) return prop->mAssignCallback(this, args);
            }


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

            return ValueObject::onMethodCallGetAssignPtr(env,methodNameSymbolId, args);
        }
        // -------------------------------------------------------------------------
        inline size_t VectorValueObject::onGetArraySize(){
            return mElements.size();
        }
        inline Value* VectorValueObject::onGetArrayIndexPtr(size_t arrayIndex) {
            if (mElements.size() > arrayIndex) {
                return  &mElements.at(arrayIndex);
            }
            Tools::warnf("Vector Object index out of bounds: %zu\n", arrayIndex);
            return nullptr;
        }
        // -------------------------------------------------------------------------
        template<typename Callback>
        void VectorValueObject::iterateWithLambda( Environment& env, FunctionMap::ScriptFunction* sf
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

        size_t VectorValueObject::findFirstMatch( Environment& env, FunctionMap::ScriptFunction* sf, bool targetState)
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
        // TODO : should split this!
        // -------------------------------------------------------------------------
        bool VectorValueObject::onFillMethod(Environment& env, ValueSpan args, Value& ret) {
            // set GarbageCollection lock/unlock
            GarbageCollectionLockGuard guard;

            const Value& countValue = args[0];
            if (!countValue.isNumber()) {
                Tools::errorf("Usage ->fill count value or lambda");
                ret = NumberNullValue;
                return true;
            }

            bool isLambda = false;
            FunctionMap::ScriptFunction* sf = nullptr;

            const Value& fillValue = args[1];

            ValueObject* cloneParent = nullptr;
            if (fillValue.isObjectPointer()) {
                cloneParent = fillValue.asPointerObject();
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
            else if (fillValue.isAnyNativeStruct()) {
                if (!NativeStructRegistry::canClone(fillValue)) {
                    return false;
                }
                 uint32_t count = countValue.getUInt();
                for (uint32_t i = 0; i < count; i++){
                    Value structClone = NativeStructRegistry::clone(fillValue);
                    if (structClone == NaNValue)  return false;
                    pushElement(structClone);
                }

                // early out
                ret = Value(this);
                return true;
            }
            else if(fillValue.isFunctionId()) {
                if (!FunctionMap::ValidateLambda(fillValue, 0, "Usage: ->fill(count,fn([index], [this]))", sf))[[unlikely]]
                    return false;

                isLambda = true;
            }

            uint32_t count = countValue.getUInt();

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

                    pushElement(clone);
                }
            }
            else if (isLambda && sf) {
                U32 paramCount = sf->parameterNames.size();
                GarbageCollectionLockGuard guard;
                ValueVector p(paramCount);
                for (uint32_t i = 0; i < count; i++){
                    if (paramCount > 0 ) {
                        p[0] = Value(static_cast<U32>(i));
                        if (paramCount > 1) {
                            p[1] = Value(this);
                        }
                    }
                    pushElement( FunctionMap::CallScriptFunction(env,sf,p));
                }
            }
            else {
                for (uint32_t i = 0; i < count; i++){
                    mElements.push_back(fillValue);
                }
            }

            ret = Value(this);
            return true;

        }

        // -------------------------------------------------------------------------
        bool VectorValueObject::onMethodCall(Environment& env, uint32_t methodId
                    ,  ValueSpan args, Value& ret)
        {
            // TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO !
            if (const auto* prop = FindUserObjectProperty(TypeVectorObject, methodId)) {
                if (prop->mCallback) return prop->mCallback(this, args, ret);
            }

            if ( mPushProp.matchMethod(methodId, args)) {
                if (!pushElement(args[0])) return false;
                ret= Value(this);
                return true;
            }
            else if (mPopProp.matchMethod(methodId,args)) {
                if (mElements.size() > 0) {
                    ret = Value(mElements.back());
                    // if (ret.isObjectPointer()) ret.asPointerObject()->setAssigned(false);
                    ret.Release();
                    mElements.pop_back();
                } else {
                    ret= Value();
                }
                return true;
            }
            else if (mSizeProp.matchMethod(methodId, args)) {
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
            else if (mSetProp.matchMethod(methodId,args))  {
                // slowdown a bit but need it for GarbageCollection
                Value pre = mElements[args[0].getInt()];
                // if (pre.isObjectPointer()) pre.asPointerObject()->setAssigned(false);
                pre.Release();
                mElements[args[0].getInt()] = args[1];
                const Value& newValue =  args[1];

                if (newValue.isObjectPointer()) {
                    if (newValue.asPointerObject() == this) {
                        env.PrintRuntimeError("Can NOT add myself to me!");
                        ret = NumberNullValue;
                        return false;
                    }
                    // NOTE need also nativ struct! newValue.asPointerObject()->setAssigned(true);
                }
                newValue.Assign();

                ret = Value(this);
                return true;
            }
            else if (methodId == mFrontProp.mSymbolId) {
                if (!mFrontProp.ValidateArgs(args)) return false;
                ret = Value(mElements.front());
                return true;
            }
            else if (mShiftProp.matchMethod(methodId, args) == 1) {
                if (mElements.empty()) {
                    ret = NumberNullValue;
                    return true;
                }
                ret = Value(mElements.front());
                mElements.erase(mElements.begin());
                return true;
            }
            else if (mBackProp.matchMethod(methodId,args)) {
                ret = Value(mElements.back());
                return true;
            }
            else if (mAppendProp.matchMethod(methodId,args)) {
                for (auto& arg: args) {
                    this->mElements.push_back(arg);
                }
                ret = Value(this);
                return true;
            }
            else if (mClearProp.matchMethod(methodId,args)) {
                this->mElements.clear();
                ret = Value(this);
                return true;
            }
            else if (mFillProp.matchMethod(methodId, args) == 1) {
                return onFillMethod(env,args,ret);
            }
            else if (mMapProp.matchMethod(methodId, args) == 1) {
                FunctionMap::ScriptFunction* sf = nullptr;
                if (!FunctionMap::ValidateLambda(args[0], 1, "Usage: ->map(fn(value, [index], [this]))", sf))[[unlikely]]
                    return false;

                VectorValueObject* result = new VectorValueObject();
                result->mElements.resize(mElements.size());

                iterateWithLambda(env, sf, 0, [&](const Value&, Value& res, size_t i) {
                    // if (res.isObjectPointer()) res.asPointerObject()->setAssigned(true);
                    res.Assign();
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
                result->mElements.reserve(mElements.size());

                iterateWithLambda(env, sf, 0, [&](const Value& elem, Value& res, size_t) {
                    if (res.getBool()) {
                        // if (elem.isObjectPointer()) elem.asPointerObject()->setAssigned(true);
                        elem.Assign();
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
    // -------------------------------------------------------------------------
    void RegisterVectorFunctions(Environment& env) {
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
            size_t count = args.size();
            if (count > 0) {
                arr->reserveElements(count);
                for (auto& arg: args) {
                    arr->pushElement(arg);
                }
            }
            return true;
        }, "Return a new Vector Object. Optional fill with the given values.");
    }

}
