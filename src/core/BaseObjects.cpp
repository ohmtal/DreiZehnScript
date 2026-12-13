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
#include <algorithm>
#include "core/Value.h"
#include "core/ValueObject.h"
#include "core/FunctionMap.h"
#include "BaseObjects.h"
#include <syntax13/Syntax13.h>
namespace DreiZehn {

    // ============================ Object ==================================
    BaseValueObject* BaseValueObject::Construct() {
        return new BaseValueObject();
    }
    // ============================ KeyValueObject ==================================
    KeyValueObject* KeyValueObject::Construct(const std::string& key, const Value& value) {
            return new KeyValueObject(key,value);
    }

    std::string KeyValueObject::toString() {
        return std::string(SymbolTable::getName( mKeyId)  + " => " + mValue.toString());
    }

    KeyValueObject::KeyValueObject(const std::string& key, const Value& value): ValueObject(TypeKeyValueObject){
        mSupportClone = false;
        mAutoCreateDynamicFields = false;
        mKeyId = SymbolTable::insert( key );
        mValue = value;
    }

    KeyValueObject::KeyValueObject() : ValueObject(TypeKeyValueObject){
        mSupportClone = false;
        mAutoCreateDynamicFields = false;
    }

    void KeyValueObject::Dump(){
        ValueObject::Dump();
        Tools::printf("%s => %s\n", SymbolTable::getName( mKeyId).c_str(), mValue.toString().c_str());
    }

    Value* KeyValueObject::getValuePtr() {
        return &mValue;
    }
    const std::string& KeyValueObject::getKey(){
        return SymbolTable::getName(mKeyId);
    }

    void KeyValueObject::RegisterSymbols(){
         static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;
         RegisterAutoFunction("KeyValue::new",&KeyValueObject::Construct,{},"Constructor of KeyValue which can be combined with Struct or Array.");
         RegisterAutoAssignMethod( TypeKeyValueObject, "value", &KeyValueObject::getValuePtr,{},"Get or set the value.");
         RegisterAutoMethod(TypeKeyValueObject, "key", &KeyValueObject::getKey,{},"Get the key name.");

    }
     // ============================ StructObject ==================================
    StructObject::StructObject(ValueSpan args) : ValueObject(TypeStructObject){
        mSupportClone = true;
        mAutoCreateDynamicFields = false;

        for(int64_t i = 0; i <  args.size() ; i++) {
            Value v = NumberNullValue;

            uint32_t id = 0;
            std::string fieldName = "";

            if (args[i].isObjectPointer() && (args[i].asPointerObject()->mType == TypeKeyValueObject )) {
                KeyValueObject* kv = static_cast<KeyValueObject*>(args[i].asPointerObject());
                id = kv->mKeyId;
                fieldName = SymbolTable::getName(id);
                v = kv->mValue;

            } else if (args[i].isString()) {
                fieldName = args[i].getStringRef();
                id = SymbolTable::insert(fieldName);
            } else {
                continue;
            }

            //FIXME Syntax13
            if (!Syntax13::isValidVariableName(fieldName)) {
                Tools::warnf("Field `%s` is not a valid variable name\n", fieldName.c_str());
                continue;
            }

            insertUpdateDynamicField(id, v);
        }
    }

    // NOTE: new RangeValueSpan - see also TypedRangeSpan :) this rocks!!!!!
    uint32_t StructObject::setValues(RangeValueSpan<1, 255> args) {
        size_t count = std::min(args.size(), mDynamicFieldValues.size());

        for(size_t i = 0; i < count; i++) {
            mDynamicFieldValues[i] = std::make_unique<Value>(args[i]);
        }
        return (uint32_t)count;
    }


    StructObject* StructObject::Construct(RangeValueSpan<1, 255> args) {
        for(size_t i = 0; i < args.size(); i++) {
            if (!args[i].isString() && !(args[i].isObjectPointer() && (args[i].asPointerObject()->mType == TypeKeyValueObject ))) {
                Tools::errorf("Usage Struct::new [string field || KeyValue] [ string field || KeyValue ] ...\n");
                return nullptr;
            }
        }
        return new StructObject(args);
    }


    void StructObject::RegisterSymbols(){
        static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;
        RegisterAutoMethod(TypeStructObject,"set",&StructObject::setValues,{},"set values for each field.");
        RegisterAutoFunction("Struct::new",&StructObject::Construct,{},"Constructor of Struct. return a Struct, @params [string fieldname] or [KeyValue ] ....");
    }

    // ============================ ArrayObject ==================================
    ArrayObject::ArrayObject(ValueSpan args)  : ValueObject(TypeArrayObject){
        mSupportClone = true;
        mValidateFieldName = false;

        for(int64_t i = 0; i <  args.size() ; i++) {
            Value v = NumberNullValue;

            uint32_t id = 0;
            std::string fieldName = "";

            if (args[i].isObjectPointer() && (args[i].asPointerObject()->mType == TypeKeyValueObject )) {
                KeyValueObject* kv = static_cast<KeyValueObject*>(args[i].asPointerObject());
                id = kv->mKeyId;
                fieldName = SymbolTable::getName(id);
                v = kv->mValue;

            } else if (args[i].isString()) {
                fieldName = args[i].getStringRef();
                id = SymbolTable::insert(fieldName);
            } else {
                continue;
            }

            insertUpdateDynamicField(id, v);
        }
    }

    ArrayObject* ArrayObject::Construct(RangeValueSpan<0, 255> args) {
        for(size_t i = 0; i < args.size(); i++) {
            if (!args[i].isString() && !(args[i].isObjectPointer() && (args[i].asPointerObject()->mType == TypeKeyValueObject ))) {
                Tools::errorf("Usage Array::new [string field || KeyValue] [ string field || KeyValue ] ...\n");
                return nullptr;
            }
        }
        return new ArrayObject(args);
    }
    ValueObject* ArrayObject::clone(){
        ArrayObject* clone = new ArrayObject();
        ValueObject::cloneBase(clone);
        return clone;
    }

    void ArrayObject::PrintTree(int depth){
        uint32_t keyindex = 0;
        for (uint32_t i = 0; i < mDynamicFieldValues.size(); i++) {
            SymbolIdByIndex(i, keyindex);
            const std::string key = SymbolTable::getName(keyindex);
            const Value* value = mDynamicFieldValues[i].get();
            if (value->isObjectPointer() && value->asPointerObject()->mType == TypeArrayObject) {
                for (int j = 0; j < depth; j++) Tools::printf("│  ");
                Tools::printf("├──┬ %s\n", key.c_str());
                static_cast<ArrayObject*>(value->asPointerObject())->PrintTree( depth + 1 );
            } else {
                for (int j = 0; j < depth; j++) Tools::printf("│  ");
                if (i == mDynamicFieldValues.size() - 1 )  Tools::printf("└── ");
                else Tools::printf("├── ");
                Tools::printf("%s => %s\n", key.c_str(), value->toString().c_str());
            }
        }
    }

    U32 ArrayObject::getCount() {
        return (uint32_t)mDynamicFieldValues.size();
    }
    const std::string& ArrayObject::getKey(U32 index) {
         uint32_t symId = 0;
         if (SymbolIdByIndex(index,symId) ) {
            return SymbolTable::getName(symId);
         } else  {
            static std::string invalid = "invalid index";
            return invalid;
         }
    }
    Value* ArrayObject::getValue(U32 index) {
        return getDynamicFieldPtrByIndex(index);
    }

    void ArrayObject::RegisterSymbols(){
        static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;
        RegisterAutoMethod(TypeArrayObject, "count", &ArrayObject::getCount,{},"get the count of entries");
        RegisterAutoMethod(TypeArrayObject, "size", &ArrayObject::getCount,{},"get the count of entries alias for count");
        RegisterAutoMethod(TypeArrayObject, "key", &ArrayObject::getKey,{},"get a key at index");
        RegisterAutoAssignMethod(TypeArrayObject, "value", &ArrayObject::getValue,{},"get or set a value at index");
        RegisterAutoMethod(TypeArrayObject, "tree", &ArrayObject::PrintTree,std::make_tuple(0),"print a tree of the array - optional int depth");

        RegisterAutoFunction("Array::new",  &ArrayObject::Construct, {}
            , "Constructor of Array. return a Array, @params [string fieldname] or [KeyValue ] ....");

    }

    // ============================ RegisterBaseObject ==================================
    void RegisterBaseObject(DreiZehn::Environment& env) {
        static bool registered = false; if (registered) return; registered = true;
        using namespace FunctionMap;

        // ---------------------------------------------------------------------
        // ValueObject
        // ---------------------------------------------------------------------
        ValueObject::RegisterSymbols();
        // ---------------------------------------------------------------------
        // KeyValue Objects
        // ---------------------------------------------------------------------
        KeyValueObject::RegisterSymbols();
        // ---------------------------------------------------------------------
        // Base Objects
        // ---------------------------------------------------------------------
        RegisterAutoFunction("Object::new",&BaseValueObject::Construct,{},"Constructor of Object. return Object");
        // ---------------------------------------------------------------------
        // Struct / Array
        // ---------------------------------------------------------------------
        StructObject::RegisterSymbols();
        ArrayObject::RegisterSymbols();
        // ---------------------------------------------------------------------
        // Helper
        // ---------------------------------------------------------------------
        RegisterFunction("obj::isType", [](ValueSpan args, Value& ret) -> bool {
            if(args.size() != 2  || !args[1].isNumber()) {
                Tools::errorf("Usage obj::isType var Type\n");
                return true;
            }
            if ( !args[0].isObjectPointer()) {
                ret = Value(0);
                return true;
            }

            bool isType = args[0].asPointerObject()->mType == args[1].asUInt();
            ret = Value(isType);
            return true;
        },"Constructor of Array. return a Array, @params [string fieldname] or [KeyValue ] ....");
    }
} // namespace
