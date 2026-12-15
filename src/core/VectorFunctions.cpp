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
    IMPLEMENT_CLASS(VectorValueObject, TypeVectorObject);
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
    VectorValueObject* VectorValueObject::pushElement(const Value& value) {
        if (value.isObjectPointer()) {
            if (value.asPointerObject() == this) [[unlikely]] {
                //silent env.PrintRuntimeError("Can NOT add myself to me!");
                return nullptr;
            }
        }
        value.Assign();

        mElements.push_back(value);
        return this;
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
        static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;

        RegisterAutoMethod(TypeVectorObject,"push",&VectorValueObject::pushElement,{},"push a value to the end of the Vector and return the Vector");
        RegisterAutoMethod(TypeVectorObject,"pop",&VectorValueObject::popElement,{},"pop the last value and return it");
        RegisterAutoMethod(TypeVectorObject,"size",&VectorValueObject::getSize,{},"get to size (count)");
        RegisterAutoAssignMethod(TypeVectorObject,"at",&VectorValueObject::atElement,{},"get a assignable Element at position");
        RegisterAutoAssignMethod(TypeVectorObject,"get",&VectorValueObject::atElement,{},"get a assignable Element at position (alias for at)");
        RegisterAutoMethod(TypeVectorObject,"set",&VectorValueObject::setElement,{},"set a value at index and return the Vector");
        RegisterAutoAssignMethod(TypeVectorObject,"front",&VectorValueObject::frontElement,{},"get the first Element (assignable)");
        RegisterAutoAssignMethod(TypeVectorObject,"back",&VectorValueObject::backElement,{},"get the last Element (assignable)");
        RegisterAutoMethod(TypeVectorObject,"shift",&VectorValueObject::shiftElement,{},"get the first value and remove it");
        RegisterAutoMethod(TypeVectorObject,"append",&VectorValueObject::appendElements,{},"append up to 32 elements");
        RegisterAutoMethod(TypeVectorObject,"clear",&VectorValueObject::clearElements,{},"clear the list ");

        RegisterAutoMethod(TypeVectorObject,"fill",&VectorValueObject::doFill,{},"(count, value | fn([index],[this]) )fill the vector with count values and return the vector");

        RegisterAutoMethod(TypeVectorObject,"map",&VectorValueObject::doMap,{},
            "(fn(value, [index], [this]): boolean) return a new Vector object with values modified by the lambda function"
        );

        RegisterAutoMethod(TypeVectorObject,"filter",&VectorValueObject::doFilter,{},
            "(fn(value, [index], [this]): boolean) return a new Vector object filtered by the lambda function"
        );
        RegisterAutoMethod(TypeVectorObject,"reduce",&VectorValueObject::doReduce,std::make_tuple(NaNValue),
            "(fn(accumulator, currentValue, [index], [this]): value), initialValue) reduce the list to one value"
        );

        RegisterAutoMethod(TypeVectorObject,"find",&VectorValueObject::doFind,std::make_tuple(0),
            "(fn(value, [index], [this], offset = 0): boolean) return the first match Value filtered by the lambda function condition"
        );

        RegisterAutoMethod(TypeVectorObject,"some",&VectorValueObject::doSome,std::make_tuple(NaNValue),
                "(fn(value, [index], [this]): boolean) return true if some values match the  lambda function condition"
        );

        RegisterAutoMethod(TypeVectorObject,"every",&VectorValueObject::doEvery,{},
            "(fn(value, [index], [this]): boolean) return true if every values match the  lambda function condition"
        );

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
    // // // -------------------------------------------------------------------------
    // // Value* VectorValueObject::onMethodCallGetAssignPtr(Environment& env,uint32_t methodNameSymbolId,  ValueSpan args)
    // // {
    // //
    // //
    // //     if (mAtProp.matchMethod(methodNameSymbolId, args) == 1) {
    // //         if (mElements.size() > args[0].getInt()) {
    // //             return &mElements.at(args[0].getInt());
    // //         }
    // //         return nullptr;
    // //     }
    // //     else if (mGetProp.matchMethod(methodNameSymbolId, args) == 1 ) {
    // //         if (mElements.size() > args[0].getInt()) {
    // //             return &mElements.at(args[0].getInt());
    // //         }
    // //         return nullptr;
    // //     }
    // //
    // //     return ValueObject::onMethodCallGetAssignPtr(env,methodNameSymbolId, args);
    // // }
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

    size_t VectorValueObject::findFirstMatch( Environment& env
                , FunctionMap::ScriptFunction* sf
                , bool targetState, size_t offset )
    {
        GarbageCollectionLockGuard guard;
        const size_t paramCount = sf->parameterNames.size();
        ValueVector p(paramCount);

        for (size_t i = offset; i < mElements.size(); ++i) {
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
    // bool VectorValueObject::onFillMethod(Environment& env, ValueSpan args, Value& ret) {
    Value VectorValueObject::doFill(U32 count,  const Value& fillValue) {

        if (!mEnvPtr) return NaNValue;

        // set GarbageCollection lock/unlock
        GarbageCollectionLockGuard guard;

        bool isLambda = false;
        FunctionMap::ScriptFunction* sf = nullptr;

        ValueObject* cloneParent = nullptr;
        if (fillValue.isObjectPointer()) {
            cloneParent = fillValue.asPointerObject();
            if (cloneParent == this) {
                Tools::errorf("Sorry cant fill myself as a clone\n");
                return NaNValue;
            }
            if (!cloneParent->mSupportClone) {
                Tools::errorf("Sorry the object %s does not support cloneing!\n"
                , cloneParent->mClassName.c_str());
                return NaNValue;
            }
        }
        else if (fillValue.isAnyNativeStruct()) {
            if (!NativeStructRegistry::canClone(fillValue)) {
                return NaNValue;
            }
            mElements.clear();
            mElements.reserve(count);
            for (uint32_t i = 0; i < count; i++){
                Value structClone = NativeStructRegistry::clone(fillValue);
                if (structClone == NaNValue)  return NaNValue;
                pushElement(structClone);
            }

            // early out
            return Value(this);
        }
        else if(fillValue.isFunctionId()) {
            if (!FunctionMap::ValidateLambda(fillValue, 0, "Usage: ->fill(count,fn([index], [this]))", sf))[[unlikely]]
                return NaNValue;

            isLambda = true;
        }

        mElements.clear();
        mElements.reserve(count);
        if (cloneParent != nullptr) {
            ValueObject* clone = nullptr;
            for (uint32_t i = 0; i < count; i++){
                clone = cloneParent->clone();
                if (!clone) {
                    Tools::errorf("Runtime Error: fill Vector: Cloning of %s failed!"
                    , cloneParent->mClassName.c_str());
                    return NaNValue;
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
                pushElement( FunctionMap::CallScriptFunction(*mEnvPtr,sf,p));
            }
        }
        else {
            for (uint32_t i = 0; i < count; i++){
                mElements.push_back(fillValue);
            }
        }

        return Value(this);

    }

    // -------------------------------------------------------------------------
    VectorValueObject* VectorValueObject::doMap(const Value& lambdaValue) {
        if (!mEnvPtr) return nullptr;
        FunctionMap::ScriptFunction* sf = nullptr;
        if (!FunctionMap::ValidateLambda(lambdaValue, 1, "Usage: ->map(fn(value, [index], [this]))", sf))[[unlikely]]
            return nullptr;

        VectorValueObject* result = new VectorValueObject();
        result->mElements.resize(mElements.size());

        iterateWithLambda(*mEnvPtr, sf, 0, [&](const Value&, Value& res, size_t i) {
            res.Assign();
            result->mElements[i] = res;
        });

        return result;
    }
    // -------------------------------------------------------------------------
    VectorValueObject* VectorValueObject::doFilter(const Value& lambdaValue) {
        if (!mEnvPtr) return nullptr;
        FunctionMap::ScriptFunction* sf = nullptr;
        if (!FunctionMap::ValidateLambda(lambdaValue, 1, "Usage: ->filter(fn(value, [index], [this]))", sf))[[unlikely]]
            return nullptr;

        VectorValueObject* result = new VectorValueObject();
        result->mElements.reserve(mElements.size());

        iterateWithLambda(*mEnvPtr, sf, 0, [&](const Value& elem, Value& res, size_t) {
            if (res.getBool()) {
                elem.Assign();
                result->mElements.push_back(elem);
            }
        });
        return result;
    }
    // -------------------------------------------------------------------------
    Value VectorValueObject::doReduce(const Value& lambdaValue, const Value& initialValue) {
        if (!mEnvPtr) return NaNValue;
        FunctionMap::ScriptFunction* sf = nullptr;
        if (!FunctionMap::ValidateLambda(lambdaValue, 2,
            "Usage: ->reduce(fn(accumulator, currentValue, [index], [this]),[initialValue])", sf)) [[unlikely]]
            return NaNValue;

        Value result;
        size_t startIndex = 0;
        if (initialValue != NaNValue) {
            result = initialValue;
        } else {
            if (mElements.empty()) [[unlikely]] {
                return NaNValue;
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
            result  = FunctionMap::CallScriptFunction(*mEnvPtr,sf,p);
        }

        return result;
    }
    // -------------------------------------------------------------------------
    Value VectorValueObject::doFind(const Value& lambdaValue,U32 offset) {
        if (!mEnvPtr) return NaNValue;
        FunctionMap::ScriptFunction* sf = nullptr;
        if (!FunctionMap::ValidateLambda(lambdaValue, 1, "Usage: ->find(fn(value, [index], [this]))", sf)) return false;
        size_t idx = findFirstMatch(*mEnvPtr, sf, true, offset);
        return (idx < mElements.size()) ? mElements[idx] : NaNValue;
    }
    // -------------------------------------------------------------------------
    bool VectorValueObject::doSome(const Value& lambdaValue) {
        if (!mEnvPtr) return false;
        FunctionMap::ScriptFunction* sf = nullptr;
        if (!FunctionMap::ValidateLambda(lambdaValue, 1, "Usage: ->some(fn(value, [index], [this]))", sf)) return false;
        return (findFirstMatch(*mEnvPtr, sf, true) < mElements.size());
    }
    bool VectorValueObject::doEvery(const Value& lambdaValue) {
        if (!mEnvPtr) return false;
        FunctionMap::ScriptFunction* sf = nullptr;
        if (!FunctionMap::ValidateLambda(lambdaValue, 1, "Usage: ->every(fn(value, [index], [this]))", sf)) return false;
        return (findFirstMatch(*mEnvPtr, sf, false) == mElements.size());
    }
    // -------------------------------------------------------------------------
    // // // bool VectorValueObject::onMethodCall(Environment& env, uint32_t methodId
    // // //             ,  ValueSpan args, Value& ret)
    // // // {
    // // //
    // // //     // if ( mPushProp.matchMethod(methodId, args)) {
    // // //     //     if (!pushElement(args[0])) return false;
    // // //     //     ret= Value(this);
    // // //     //     return true;
    // // //     // }
    // // //     // else
    // // //     // if (mPopProp.matchMethod(methodId,args)) {
    // // //     //     if (mElements.size() > 0) {
    // // //     //         ret = Value(mElements.back());
    // // //     //         // if (ret.isObjectPointer()) ret.asPointerObject()->setAssigned(false);
    // // //     //         ret.Release();
    // // //     //         mElements.pop_back();
    // // //     //     } else {
    // // //     //         ret= Value();
    // // //     //     }
    // // //     //     return true;
    // // //     // }
    // // //     // else if (mSizeProp.matchMethod(methodId, args)) {
    // // //     //     ret = Value(static_cast<int>(mElements.size()));
    // // //     //     return true;
    // // //     // }
    // // //     // else if (methodId == mGetProp.mSymbolId|| methodId == mAtProp.mSymbolId) {
    // // //     //     if (!mGetProp.ValidateArgs(args)) return false;
    // // //     //     if (mElements.size() > args[0].getInt()) {
    // // //     //         ret = Value(mElements.at(args[0].getInt()));
    // // //     //     }
    // // //     //     return true;
    // // //     // }
    // // //     // else if (mSetProp.matchMethod(methodId,args))  {
    // // //     //     // slowdown a bit but need it for GarbageCollection
    // // //     //     Value pre = mElements[args[0].getInt()];
    // // //     //     // if (pre.isObjectPointer()) pre.asPointerObject()->setAssigned(false);
    // // //     //     pre.Release();
    // // //     //     mElements[args[0].getInt()] = args[1];
    // // //     //     const Value& newValue =  args[1];
    // // //     //
    // // //     //     if (newValue.isObjectPointer()) {
    // // //     //         if (newValue.asPointerObject() == this) {
    // // //     //             env.PrintRuntimeError("Can NOT add myself to me!");
    // // //     //             ret = NumberNullValue;
    // // //     //             return false;
    // // //     //         }
    // // //     //         // NOTE need also nativ struct! newValue.asPointerObject()->setAssigned(true);
    // // //     //     }
    // // //     //     newValue.Assign();
    // // //     //
    // // //     //     ret = Value(this);
    // // //     //     return true;
    // // //     // }
    // // //     // else if (methodId == mFrontProp.mSymbolId) {
    // // //     //     if (!mFrontProp.ValidateArgs(args)) return false;
    // // //     //     ret = Value(mElements.front());
    // // //     //     return true;
    // // //     // }
    // // //     // else if (mShiftProp.matchMethod(methodId, args) == 1) {
    // // //     //     if (mElements.empty()) {
    // // //     //         ret = NumberNullValue;
    // // //     //         return true;
    // // //     //     }
    // // //     //     ret = Value(mElements.front());
    // // //     //     mElements.erase(mElements.begin());
    // // //     //     return true;
    // // //     // }
    // // //     // else if (mBackProp.matchMethod(methodId,args)) {
    // // //     //     ret = Value(mElements.back());
    // // //     //     return true;
    // // //     // }
    // // //     // else if (mAppendProp.matchMethod(methodId,args)) {
    // // //     //     for (auto& arg: args) {
    // // //     //         this->mElements.push_back(arg);
    // // //     //     }
    // // //     //     ret = Value(this);
    // // //     //     return true;
    // // //     // }
    // // //     // else if (mClearProp.matchMethod(methodId,args)) {
    // // //     //     this->mElements.clear();
    // // //     //     ret = Value(this);
    // // //     //     return true;
    // // //     // }
    // // //     // else
    // // //     // if (mFillProp.matchMethod(methodId, args) == 1) {
    // // //     //     return onFillMethod(env,args,ret);
    // // //     // }
    // // //     // else
    // // //     // if (mMapProp.matchMethod(methodId, args) == 1) {
    // // //     //     FunctionMap::ScriptFunction* sf = nullptr;
    // // //     //     if (!FunctionMap::ValidateLambda(args[0], 1, "Usage: ->map(fn(value, [index], [this]))", sf))[[unlikely]]
    // // //     //         return false;
    // // //     //
    // // //     //     VectorValueObject* result = new VectorValueObject();
    // // //     //     result->mElements.resize(mElements.size());
    // // //     //
    // // //     //     iterateWithLambda(env, sf, 0, [&](const Value&, Value& res, size_t i) {
    // // //     //         // if (res.isObjectPointer()) res.asPointerObject()->setAssigned(true);
    // // //     //         res.Assign();
    // // //     //         result->mElements[i] = res;
    // // //     //     });
    // // //     //
    // // //     //     ret = Value(result);
    // // //     //     return true;
    // // //     // }
    // // //     // else
    // // //     // if (mFilterProp.matchMethod(methodId, args) == 1 ) {
    // // //     //     FunctionMap::ScriptFunction* sf = nullptr;
    // // //     //     if (!FunctionMap::ValidateLambda(args[0], 1, "Usage: ->filter(fn(value, [index], [this]))", sf))[[unlikely]]
    // // //     //         return false;
    // // //     //
    // // //     //     VectorValueObject* result = new VectorValueObject();
    // // //     //     result->mElements.reserve(mElements.size());
    // // //     //
    // // //     //     iterateWithLambda(env, sf, 0, [&](const Value& elem, Value& res, size_t) {
    // // //     //         if (res.getBool()) {
    // // //     //             // if (elem.isObjectPointer()) elem.asPointerObject()->setAssigned(true);
    // // //     //             elem.Assign();
    // // //     //             result->mElements.push_back(elem);
    // // //     //         }
    // // //     //     });
    // // //     //
    // // //     //     ret = Value(result);
    // // //     //     return true;
    // // //     // }
    // // //     // else
    // // //     // if (mReduceProp.matchMethod(methodId, args) == 1) {
    // // //     //     FunctionMap::ScriptFunction* sf = nullptr;
    // // //     //     if (!FunctionMap::ValidateLambda(args[0], 2,
    // // //     //         "Usage: ->reduce(fn(accumulator, currentValue, [index], [this]),[initialValue])", sf)) [[unlikely]]
    // // //     //         return false;
    // // //     //
    // // //     //     Value result;
    // // //     //     size_t startIndex = 0;
    // // //     //     if (args.size() > 1) {
    // // //     //         result = args[1];
    // // //     //     } else {
    // // //     //         if (mElements.empty()) [[unlikely]] {
    // // //     //             ret = NaNValue;
    // // //     //             return true;
    // // //     //         }
    // // //     //         result = mElements[0];
    // // //     //         startIndex = 1;
    // // //     //     }
    // // //     //     U32 paramCount = sf->parameterNames.size();
    // // //     //     GarbageCollectionLockGuard guard;
    // // //     //     ValueVector p(paramCount);
    // // //     //     for (size_t i = startIndex; i < mElements.size(); i++) {
    // // //     //         p[0] = result;
    // // //     //         p[1] = mElements[i];
    // // //     //         if (paramCount > 2 ) {
    // // //     //             p[2] = Value(static_cast<U32>(i));
    // // //     //             if (paramCount > 3) {
    // // //     //                 p[3] = Value(this);
    // // //     //             }
    // // //     //         }
    // // //     //         result  = FunctionMap::CallScriptFunction(env,sf,p);
    // // //     //     }
    // // //     //
    // // //     //     ret = result;
    // // //     //     return true;
    // // //     // }
    // // //     // else
    // // //     if (mFindProp.matchMethod(methodId, args)== 1) {
    // // //         FunctionMap::ScriptFunction* sf = nullptr;
    // // //         if (!FunctionMap::ValidateLambda(args[0], 1, "Usage: ->find(fn(value, [index], [this]))", sf)) return false;
    // // //         size_t idx = findFirstMatch(env, sf, true);
    // // //         ret = (idx < mElements.size()) ? mElements[idx] : NaNValue;
    // // //         return true;
    // // //     }
    // // //     else if (mSomeProp.matchMethod(methodId, args)== 1) {
    // // //         FunctionMap::ScriptFunction* sf = nullptr;
    // // //         if (!FunctionMap::ValidateLambda(args[0], 1, "Usage: ->some(fn(value, [index], [this]))", sf)) return false;
    // // //         ret = Value(findFirstMatch(env, sf, true) < mElements.size());
    // // //         return true;
    // // //     }
    // // //     else if (mEveryProp.matchMethod(methodId, args)== 1) {
    // // //         FunctionMap::ScriptFunction* sf = nullptr;
    // // //         if (!FunctionMap::ValidateLambda(args[0], 1, "Usage: ->every(fn(value, [index], [this]))", sf)) return false;
    // // //         ret = Value(findFirstMatch(env, sf, false) == mElements.size());
    // // //         return true;
    // // //     }
    // // //
    // // //     return ValueObject::onMethodCall(env, methodId, args, ret);
    // // // }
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
