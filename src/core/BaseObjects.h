//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Base Objects
// - Object the implementation of the base ValueObject
// - Struct with fixed fields defined on constructor
// - Array also using the Dynamic Fields like Object and Struct but allowes n
//         non variable conform key names and field getter is disabled.
//-----------------------------------------------------------------------------
#pragma once

#include <algorithm>
#include "core/Value.h"
#include "core/ValueObject.h"
#include "core/FunctionMap.h"
#include "templates/Trampolin.h"

namespace DreiZehn {

    inline const int TypeKeyValueObject =  RegisterUserObjectType("KeyValue");
    inline const int TypeBaseObject =  RegisterUserObjectType("Object");
    inline const int TypeStructObject =  RegisterUserObjectType("Struct");
    inline const int TypeArrayObject =  RegisterUserObjectType("Array");

    // -------------------------------------------------------------------------
    // only a helper object for Array constructor
    struct KeyValueObject : public ValueObject {
        uint32_t mKeyId = 0;
        Value mValue = NumberNullValue;
        KeyValueObject() ;
        KeyValueObject(const std::string& key, const Value& value);
        std::string  toString() override;
        // -------------------------------------------------------------------------
        static void RegisterSymbols();
        // -------------------------------------------------------------------------
        void Dump() override;
    private:
        Value* getValuePtr();
        const std::string& getKey();
    };
    IMPLEMENT_CLASS(KeyValueObject, TypeKeyValueObject);
    // -------------------------------------------------------------------------
    struct BaseValueObject : public ValueObject {
        BaseValueObject() : ValueObject(TypeBaseObject) {
            mSupportClone = true;

        }
         ValueObject* clone() override {
            BaseValueObject* clone = new BaseValueObject();
            ValueObject::cloneBase(clone);
            return clone;
        }
    };
    IMPLEMENT_CLASS(BaseValueObject, TypeBaseObject);
    // -------------------------------------------------------------------------
    struct StructObject : public ValueObject {


        StructObject() : ValueObject(TypeStructObject) {
            mSupportClone = true;
            mAutoCreateDynamicFields = false;
        }

        StructObject(ValueSpan args) ;
        // -------------------------------------------------------------------------
         ValueObject* clone() override {
            StructObject* clone = new StructObject();
            ValueObject::cloneBase(clone);
            return clone;
        }
        // -------------------------------------------------------------------------
        // .... array by integer index ....
        inline size_t onGetArraySize() override{
            return mDynamicFieldValues.size();
        }
        // -------------------------------------------------------------------------
        inline Value* onGetArrayIndexPtr(size_t arrayIndex) override{
            return getDynamicFieldPtrByIndex(arrayIndex);
        }
        // .... array by string key ....
        inline Value* onGetArrayByStringSymId(uint32_t symId) override{
            return getDynamicFieldPtr(symId);
        }

        // -------------------------------------------------------------------------

        static void RegisterSymbols();
        static StructObject* Construct(RangeValueSpan<1, 999> args);
        // -------------------------------------------------------------------------
        // // // bool onMethodCall(Environment& env, uint32_t methodId,  ValueSpan args, Value& ret) override;
    private:
        // // // inline static ValueObjectProperty mSetProp;
        uint32_t setValues(RangeValueSpan<1, 999> args);
    };
    IMPLEMENT_CLASS(StructObject, TypeStructObject);
    // -------------------------------------------------------------------------
    struct ArrayObject : public ValueObject {


        ArrayObject() : ValueObject(TypeArrayObject) {
            mSupportClone = true;
            mValidateFieldName = false;
            mAutoCreateDynamicFields = false;
        }

        ArrayObject(ValueSpan args);
        // -------------------------------------------------------------------------
         ValueObject* clone() override;
        // -------------------------------------------------------------------------
        bool onGetField(uint32_t fieldSymbolId, Value& ret) override{
            return false;
        }
        Value* onGetFieldPtr(uint32_t fieldSymbolId ) override{
            Tools::warnf("Sorry fields are not supported by Array Object.\n");
            return nullptr;
        }
        // -------------------------------------------------------------------------
        // .... array by integer index ....
        inline size_t onGetArraySize() override{
            return mDynamicFieldValues.size();
        }
        // -------------------------------------------------------------------------
        inline Value* onGetArrayIndexPtr(size_t arrayIndex) override{
            return getDynamicFieldPtrByIndex(arrayIndex);
        }
        // .... array by string key ....
        inline Value* onGetArrayByStringSymId(uint32_t symId) override{
            uint32_t id = symId;
            Value* valPtr =  getDynamicFieldPtr(id);
            if (valPtr) return valPtr;
            insertUpdateDynamicField(id, NumberNullValue);
            return getDynamicFieldPtr(id);
        }

        // -------------------------------------------------------------------------
        void PrintTree(int depth = 0);

       // -------------------------------------------------------------------------
        static void RegisterSymbols();
        // -------------------------------------------------------------------------
        bool onMethodCall(Environment& env, uint32_t methodId,  ValueSpan args, Value& ret) override;
        // -------------------------------------------------------------------------
    private:
        inline static ValueObjectProperty
            mCountProp,mSizeProp,
            mValueProp,
            mKeyProp,
            mTreeProp;
    };
    IMPLEMENT_CLASS(ArrayObject, TypeArrayObject);
// ============================ RegisterBaseObject ==================================
void RegisterBaseObject(Environment& env);

} //namespace

