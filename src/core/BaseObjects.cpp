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

    // ============================ KeyValueObject ==================================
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

    // NOTE: new RangeValueSpan
    uint32_t StructObject::setValues(RangeValueSpan<1, 999> args) {
        size_t count = std::min(args.size(), mDynamicFieldValues.size());

        for(size_t i = 0; i < count; i++) {
            mDynamicFieldValues[i] = std::make_unique<Value>(args[i]);
        }
        return (uint32_t)count;
    }


    StructObject* StructObject::Construct(RangeValueSpan<1, 999> args) {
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
        // // // mSetProp   = ValueObjectProperty("set", 1,999,  "set struct Values.Usage ->set value ... ", TypeStructObject);
        RegisterAutoMethod(TypeStructObject,"set",&StructObject::setValues,{},"set values for each field.");
        RegisterAutoFunction("Struct::new",&StructObject::Construct,{},"Constructor of Struct. return a Struct, @params [string fieldname] or [KeyValue ] ....");
    }


    // // // bool StructObject::onMethodCall(Environment& env, uint32_t methodId, ValueSpan args, Value& ret) {
    // // //     if (mSetProp.matchMethod(methodId, args) == 1) {
    // // //         size_t count = std::min(args.size(), mDynamicFieldValues.size());
    // // //
    // // //         for(size_t i = 0; i < count; i++) {
    // // //             mDynamicFieldValues[i] = std::make_unique<Value>(args[i]);
    // // //         }
    // // //
    // // //         ret =  Value((uint32_t)count);
    // // //         return true;
    // // //     }
    // // //
    // // //     return ValueObject::onMethodCall(env,methodId, args, ret);
    // // // }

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

    DreiZehn::ValueObject* ArrayObject::clone(){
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

    void ArrayObject::RegisterSymbols(){
        static bool mSymbolsLoaded = false;
        if (mSymbolsLoaded) return;
        mCountProp   = ValueObjectProperty("count", 0,0,  "get the count of the array", TypeArrayObject);
        mSizeProp    = ValueObjectProperty("size", 0,0,  "(alias for count) get the count of the array", TypeArrayObject);
        mValueProp   = ValueObjectProperty("value", 1,1,  "get the value at index", TypeArrayObject);
        mKeyProp     = ValueObjectProperty("key", 1,1,  "get the key at index", TypeArrayObject);
        mTreeProp    = ValueObjectProperty("tree", 0,0,  "print a tree of the array", TypeArrayObject);
        mSymbolsLoaded = true;
    }

    bool ArrayObject::onMethodCall(Environment& env, uint32_t methodId, ValueSpan args, Value& ret){
        if (mCountProp.matchMethod(methodId, args) == 1
            || mSizeProp.matchMethod(methodId, args) == 1 )
        {
            ret =  Value((uint32_t)mDynamicFieldValues.size());
            return true;
        } else
        if (mTreeProp.matchMethod(methodId, args) == 1) {
            this->PrintTree();
            ret = Value(1);
            return true;
        } else
        if (mKeyProp.matchMethod(methodId, args)== 1) {
            uint32_t index = 0;
            if (SymbolIdByIndex(args[0].getUInt(), index) ) {
                ret = Value( SymbolTable::getName(index) );
            } else  {
                ret =  NumberNullValue;
            }
            return true;
        } else
        if (mValueProp.matchMethod(methodId, args) == 1) {
            Value* valPtr = getDynamicFieldPtrByIndex(args[0].getUInt());
            if (valPtr) ret =  *valPtr;
            else ret =  NumberNullValue;
            return true;
        } else
        return ValueObject::onMethodCall(env,methodId, args, ret);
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
        // Base Objects
        // ---------------------------------------------------------------------
        KeyValueObject::RegisterSymbols();
        RegisterFunction("KeyValue::new", [&env](ValueSpan args, Value& ret) -> bool {
            if(args.size() != 2 || !args[0].isString()) {
                Tools::errorf("Usage KeyValue::new [string key] Value\n");
                return true;
            }

            KeyValueObject* obj = new KeyValueObject(args[0].getStringRef(), args[1]);
            ret = Value(obj);

            return true;
        },"Constructor of KeyValue which can be compined with Struct or Array. Usage KeyValue::new [string key] Value");
        // ---------------------------------------------------------------------
        // Base Objects
        // ---------------------------------------------------------------------

        RegisterFunction("Object::new", [](ValueSpan args, Value& ret ) -> bool {
            BaseValueObject* obj = new BaseValueObject();
            ret = Value(obj);
            return true;
        } ,"Constructor of Object. return Object");

        // ---------------------------------------------------------------------
        StructObject::RegisterSymbols();
        // RegisterFunction("Struct::new", [](ValueSpan args, Value& ret) -> bool {
        //     if(args.size() == 0) {
        //         Tools::errorf("Usage Struct::new [string field || KeyValue] [ string field || KeyValue ] ...\n");
        //         return true;
        //     }
        //
        //     for(size_t i = 0; i < args.size(); i++) {
        //         if (!args[i].isString() && !(args[i].isObjectPointer() && (args[i].asPointerObject()->mType == TypeKeyValueObject ))) {
        //             Tools::errorf("Usage Struct::new [string field || KeyValue] [ string field || KeyValue ] ...\n");
        //             return true;
        //         }
        //     }
        //     StructObject* obj = new StructObject(args);
        //     ret = Value(obj);
        //
        //
        //     return true;
        // },"Constructor of Struct. return a Struct, @params [string fieldname] or [KeyValue ] ....");
        // ---------------------------------------------------------------------
        ArrayObject::RegisterSymbols();
        RegisterFunction("Array::new", [](ValueSpan args, Value& ret) -> bool {
            for(size_t i = 0; i < args.size(); i++) {
                if (!args[i].isString() && !(args[i].isObjectPointer() && (args[i].asPointerObject()->mType == TypeKeyValueObject ))) {
                    Tools::errorf("Usage Array::new [string field || KeyValue] [ string field || KeyValue ] ...\n");
                    return true;
                }
            }
            ArrayObject* obj = new ArrayObject(args);
            ret = Value(obj);


            return true;
        },"Constructor of Array. return a Array, @params [string fieldname] or [KeyValue ] ....");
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
