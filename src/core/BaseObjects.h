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
#include "VariableFrame.h"


namespace DreiZehn {

    inline const int TypeKeyValueObject =  RegisterUserObjectType("KeyValue");
    inline const int TypeBaseObject =  RegisterUserObjectType("Object");
    inline const int TypeStructObject =  RegisterUserObjectType("Struct");
    inline const int TypeArrayObject =  RegisterUserObjectType("Array");

    // -------------------------------------------------------------------------
    // only a helper object for Array constructor
    struct KeyValueObject : public ValueObject {
        inline static ValueObjectProperty mKeyProp, mValueProp;
        uint32_t mKeyId = 0;
        Value mValue = NumberNullValue;
        KeyValueObject() ;
        KeyValueObject(const std::string& key, const Value& value);
        std::string  toString() override;
        // -------------------------------------------------------------------------
        static void RegisterSymbols();
        bool onMethodCall(Environment& env, uint32_t methodId,  ValueSpan args, Value& ret) override;
        Value* onMethodCallGetAssignPtr(uint32_t methodNameSymbolId,  ValueSpan args) override;
        // -------------------------------------------------------------------------
        void Dump() override;
    };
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
        // -------------------------------------------------------------------------
        bool onMethodCall(Environment& env, uint32_t methodId,  ValueSpan args, Value& ret) override;
    private:
        inline static ValueObjectProperty mSetProp;
    };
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
// ============================ RegisterBaseObject ==================================
void RegisterBaseObject(Environment& env);

} //namespace

