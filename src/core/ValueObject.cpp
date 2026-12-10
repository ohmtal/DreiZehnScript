//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Value Object
//-----------------------------------------------------------------------------
#include <vector>

#include <string.h>

#include "Value.h"
#include "ValueObject.h"
#include "VariableFrame.h"
#include "FunctionMap.h"
#include "Environment.h"
#include <syntax13/Syntax13.h>

#include "templates/Trampolin.h"

namespace DreiZehn {


    // -------------------------------------------------------------------------
    int RegisterUserObjectType(std::string typeName) {

        gLastValueObjectType++;
        gUserObjectTypes[gLastValueObjectType] = {typeName};
        std::string typeIdent = "Type";
        typeIdent = typeIdent + typeName;
        FunctionMap::RegisterConstants(typeIdent, gLastValueObjectType);
        return gLastValueObjectType;
    }

    const char* GetObjectTypeName(ValueObject* object) {
        if (!object) return "";
        auto it = gUserObjectTypes.find(object->mType);
        if (it != gUserObjectTypes.end()) {
            return it->second.mName.c_str();
        }
        return "";
    }

    void UserObjectDefintion::addProperty(const ValueObjectProperty& prop) {
        mProperties.push_back(prop);
        sortProperties();
    }

    void UserObjectDefintion::addProperty(ValueObjectProperty&& prop) {
        mProperties.push_back(std::move(prop));
        sortProperties();
    }

    const ValueObjectProperty* UserObjectDefintion::findBySymbol(uint32_t symbolId) const {
        auto it = std::lower_bound(mProperties.begin(), mProperties.end(), symbolId,
                                   [](const ValueObjectProperty& prop, uint32_t id) {
                                       return prop.mSymbolId < id;
                                   });

        if (it != mProperties.end() && it->mSymbolId == symbolId) {
            return &(*it);
        }
        return nullptr;
    }


    void UserObjectDefintion::sortProperties() {
        std::sort(mProperties.begin(), mProperties.end(),
                  [](const ValueObjectProperty& a, const ValueObjectProperty& b) {
                      return a.mSymbolId < b.mSymbolId;
                  });
    }

    // -------------------------------------------------------------------------
    bool ValueObjectProperty::ValidateArgs( ValueSpan args) {
        if (args.size() < mMinParams || args.size() > mMaxParams) {
            Tools::errorf("Method %s parameter error. min:%d max:%d\n%s\n", mName.c_str(),mMinParams, mMaxParams, mHelp.c_str());
            return false;
        }
        return true;
    }

    int ValueObjectProperty::callMethod(ValueObject* object,
                        uint32_t symbolId, ValueSpan args, Value& ret) {
        if (this->mSymbolId != symbolId) return 0;
        if ( !ValidateArgs(args) ) return -1;

        if (this->mCallback == 0 ) return -2;
        bool success = (mCallback)(object, args, ret);
        if (!success) [[unlikely]] {
            Tools::errorf("Runtime Error in method: %s\n", SymbolTable::getName(symbolId).c_str());
            return -3;
        }

        return 1;
    }
    // -------------------------------------------------------------------------
    // ------------------ ValueObject
    // -------------------------------------------------------------------------

    ValueObject::ValueObject(int t) : mType(t) {
        GarbageCollection::insert(this);
        mCreationTime = Tools::time_since_start_milliseconds();
        mObjectTypeName = GetObjectTypeName(this);
    }
    // -------------------------------------------------------------------------
    ValueObject::~ValueObject() {
        if (!Globals::shutDownRUNNING)
        {
            for(auto& val: mDynamicFieldValues) {
                if (val && val->isObjectPointer()) val->asPointerObject()->setAssigned(false);
            }
        }
        mDynamicFieldValues.clear();
        mDynmaicFieldIndex.clear();
    }
    // -------------------------------------------------------------------------
    ValueObject*  ValueObject::setClassName(const std::string& name) {
        mClassName = name;
        return this;
    }
    const std::string& ValueObject::getClassName() const {
        return mClassName;
    }
    const bool ValueObject::isScriptMethod(const std::string& methodName)  {
        uint32_t loopupSymbol = SymbolTable::insert(methodName);
        return getScriptMethod(loopupSymbol) != nullptr;
    }

    const int ValueObject::getType() const{
        return mType;
    }

    bool ValueObject::isField(const std::string& name) {
        uint32_t fieldId = SymbolTable::insert(name);
        return getDynamicFieldPtr(fieldId) != nullptr;
    }



    Value ValueObject::setField(const std::string& fieldName,const Value& value) {
        if (mValidateFieldName && !Syntax13::isValidVariableName(fieldName)) {
            Tools::warnf("Field `%s` is not a valid variable name\n", fieldName.c_str());
            return NumberNullValue;
        }
        uint32_t fieldId = SymbolTable::insert(fieldName);
        Value* pre = getDynamicFieldPtr(fieldId);
        if (pre && pre->isObjectPointer())  pre->asPointerObject()->setAssigned(false);
        if (onSetField(fieldId, value))  {
            if (value.isObjectPointer()) value.asPointerObject()->setAssigned(true);
            return value;
        } else {
            return NumberNullValue;
        }

    }
    Value* ValueObject::getField(const Value& searchVal) {
        Value* valPtr = nullptr;
        if (searchVal.isString()) {
            // Value ret;
            // if (onGetField(SymbolTable::insert(searchVal.getStringRef()),ret))
            //     return ret;
            valPtr = getDynamicFieldPtr(SymbolTable::insert(searchVal.getStringRef()));

        } else {
            valPtr = getDynamicFieldPtrByIndex(searchVal.getUInt());
        }

        if (valPtr) [[likely]] {
            return valPtr;
        } else {
            Tools::warnf("Field %s not found.\n", searchVal.toString().c_str());
        }
        return (Value*)nullptr;
    }
    const std::string& ValueObject::getFieldName(U32 index) {
        uint32_t symId = 0;
        if (SymbolIdByIndex(index, symId) ) {
            return SymbolTable::getName(symId);
        } else {
            Tools::warnf("Dynamic Field at index %u not found.\n", index);
        }
        return EmptyString;
    }

    U32 ValueObject::getFieldCount() {
        return (U32)mDynamicFieldValues.size();
    }

    const int ValueObject::getAssigned() const {
        return mAssigned;
    }
    // -------------------------------------------------------------------------
    // -------------------------------------------------------------------------
    void ValueObject::RegisterSymbols() {
        // manual add we are special !
        gUserObjectTypes[0] = {"TypeValueObject"};
        RegisterAutoMethod(TypeValueObject, "setClassName", &ValueObject::setClassName, { }, "this setClassName(string name)");
        RegisterAutoMethod(TypeValueObject, "getClassName", &ValueObject::getClassName, { }, "string getClassName()");
        RegisterAutoMethod(TypeValueObject, "dump", &ValueObject::Dump, { }, "void dump(); dump the current Object");
        RegisterAutoMethod(TypeValueObject, "toString", &ValueObject::toString, { }, "string toString(); return the string representaion of the Object");
        RegisterAutoMethod(TypeValueObject, "isScriptMethod", &ValueObject::isScriptMethod, { }, "bool isScriptMethod(string name); return true if the object have this script method");
        RegisterAutoMethod(TypeValueObject, "getType", &ValueObject::getType, { }, "int getType(); return the type id of this class");
        RegisterAutoMethod(TypeValueObject, "isField", &ValueObject::isField, { }, "bool isField(string name); return true if the field exists");
        RegisterAutoMethod(TypeValueObject, "setField", &ValueObject::setField, { }, "Value setField(string name, Value); return the set field or 0 if failed");

        // NOTE RegisterAutoAssignMethod:
        RegisterAutoAssignMethod(TypeValueObject, "getField", &ValueObject::getField, { }, "Value getField(string name || int index); return get the field value");

        RegisterAutoMethod(TypeValueObject, "getFieldName", &ValueObject::getFieldName, { }, "string getFieldName(int index); return get the field name for field at index");
        RegisterAutoMethod(TypeValueObject, "getFieldCount", &ValueObject::getFieldCount, { }, "int getFieldCount(); return the count of fields");
        RegisterAutoMethod(TypeValueObject, "getAssigned", &ValueObject::getAssigned, { }, "int getAssigned(); return the count garbage collection assignments");
        RegisterAutoMethod(TypeValueObject, "clone", &ValueObject::clone, { }, "Value clone(); return the cloned object if supported");


    }
    // -------------------------------------------------------------------------
    void ValueObject::insertUpdateDynamicField(uint32_t fieldSymbolId, const Value& value) {
        auto it = mDynmaicFieldIndex.find(fieldSymbolId);
        if (it == mDynmaicFieldIndex.end()) {
            mDynamicFieldValues.push_back(std::make_unique<Value>( value )) ;
            mDynmaicFieldIndex[fieldSymbolId] = mDynamicFieldValues.size() - 1;

        } else {
            size_t index = it->second;
            mDynamicFieldValues[index] = std::make_unique<Value>(value);
        }
    }
    Value* ValueObject::getDynamicFieldPtr(uint32_t fieldSymbolId) {
        auto it = mDynmaicFieldIndex.find(fieldSymbolId);
        if (it == mDynmaicFieldIndex.end()) return nullptr;
        size_t index = it->second;
        return mDynamicFieldValues[index].get();
    }

    size_t ValueObject::getDynamicFieldCount(){
        return mDynamicFieldValues.size();
    }
    Value* ValueObject::getDynamicFieldPtrByIndex(size_t index) {
        if (index >= mDynamicFieldValues.size()) {
            Tools::warnf("Array index: %zu out of bounds (%zu).\n", index, mDynamicFieldValues.size());
            return nullptr;
        }
        return mDynamicFieldValues[index].get();
    }

    bool ValueObject::SymbolIdByIndex(size_t index, uint32_t& symbolId) {
        if (index >= mDynamicFieldValues.size()) return false;
        for (const auto& [id, mappedIndex] : mDynmaicFieldIndex) {
            if (mappedIndex == index) {
                symbolId = id;
                return true;
            }
        }
        return false;
    }


    // -------------------------------------------------------------------------
    FunctionMap::ScriptFunction* ValueObject::getScriptMethod(uint32_t methodId)  {
        FunctionMap::ScriptFunction* sf = nullptr;
        auto it = mMethodMap.find(methodId);
        if (it != mMethodMap.end()) {
            sf = it->second;
        } else {
            // lookup Object name
            std::string methodStr = SymbolTable::getName(methodId);

            // uint32_t fnId = SymbolTable::insert(std::string(mObjectTypeName + "::" + methodStr));
            // sf = FunctionMap::GetScriptFunction(fnId);
            // if (!sf && !mClassName.empty()) {
            //     fnId = SymbolTable::insert(std::string(mClassName + "::" + methodStr));
            //     sf = FunctionMap::GetScriptFunction(fnId);
            // }

            // className first !
            if (!mClassName.empty()) {
                U32 fnId = SymbolTable::insert(std::string(mClassName + "::" + methodStr));
                sf = FunctionMap::GetScriptFunction(fnId);
            }
            if (!sf) {
                uint32_t fnId = SymbolTable::insert(std::string(mObjectTypeName + "::" + methodStr));
                sf = FunctionMap::GetScriptFunction(fnId);
            }
            // add to mMethodMap
            if (sf) mMethodMap[methodId] = sf;
        }
        return sf;
    }

    // -------------------------------------------------------------------------
    std::string  ValueObject::toString() {
        char buff[64];
        snprintf(buff, sizeof(buff), "%s [%p] ", GetObjectTypeName(this), (void*)this);
        return std::string(buff);
    }
    // -------------------------------------------------------------------------
    void ValueObject::Dump() {
        // Tools::printSeparator(40);
        Tools::printf(" ----- %s [assigned:%d] [%p]----- \n", mObjectTypeName.c_str(), mAssigned, (void*) this);

        if (!mClassName.empty()) {
            Tools::printf("ClassName: %s\n",  mClassName.c_str());
            Tools::printSeparator(40);
        }



        if (mType > 0 && mType < gLastValueObjectType && gUserObjectTypes[mType].mProperties.size() > 0) {
            Tools::printf(" ----- %s Class Methods and Fields ----- \n", gUserObjectTypes[mType].mName.c_str());
            for (int i = 0; i < gUserObjectTypes[mType].mProperties.size(); i++) {
                bool isMethod = gUserObjectTypes[mType].mProperties[i].mIsMethod;
                if (isMethod) {
                    Tools::printf(" %s%s  :: %s\n",
                                  "->",
                                  gUserObjectTypes[mType].mProperties[i].mName.c_str(),
                                  gUserObjectTypes[mType].mProperties[i].mHelp.c_str()

                    );
                } else {
                        Value val = NumberNullValue;
                    onGetField(SymbolTable::insert(gUserObjectTypes[mType].mProperties[i].mName), val);
                    Tools::printf(" %s%s  :: %s  =  %s\n",
                                  ".",
                                  gUserObjectTypes[mType].mProperties[i].mName.c_str(),
                                  gUserObjectTypes[mType].mProperties[i].mHelp.c_str(),
                                  val.toString().c_str()
                    );
                }
            }
            Tools::printSeparator(40);
        }

        if (!mDynamicFieldValues.empty()) {
            Tools::printf(" ----- Dynamic Fields: %zu -----\n", mDynamicFieldValues.size());

            for (size_t index = 0 ; index <  mDynamicFieldValues.size(); index++) {
                uint32_t key = 0;
                for (const auto& [map_key, map_index] : mDynmaicFieldIndex) {
                    if (map_index == index) {
                        key = map_key;
                        break;
                    }
                }

                Tools::printf("  .%20s = %-30s [%p] [sym:%u]\n"
                , SymbolTable::getName(key).c_str()
                , mDynamicFieldValues[index]->toString().c_str()
                , mDynamicFieldValues[index].get()
                , key
                );
            }

            Tools::printSeparator(40);
        }

        if (mMethodMap.size() > 0) {
            Tools::printf(" ----- Script Methods (cached): %zu -----\n", mMethodMap.size());
            for ( auto& [key, method] : mMethodMap) {
                Tools::printf("  ->%s\n"
                , SymbolTable::getName(key).c_str()
                );
            }
        }
    }
    // -------------------------------------------------------------------------
    Value* ValueObject::onMethodCallGetAssignPtr(uint32_t methodNameSymbolId,  ValueSpan args) {


        // if (methodNameSymbolId == sGetFieldId) {
        //     if (args.size() != 1   ) {
        //         Tools::errorf("get a field value by fieldname Usage: \"fieldname\" OR index of dynamic field\n");
        //         return nullptr;
        //     }
        //     // Value* valPtr = nullptr;
        //     if (args[0].isString()) {
        //         return getDynamicFieldPtr(SymbolTable::insert(args[0].getStringRef()));
        //     } else {
        //         return getDynamicFieldPtrByIndex(args[0].getUInt());
        //     }
        // }

        // new Trampolin :D
        if (const auto* prop = FindUserObjectProperty(TypeValueObject, methodNameSymbolId)) {
            if (prop->mAssignCallback) return prop->mAssignCallback(this, args);
        }

        return nullptr;
    }
    // -------------------------------------------------------------------------
    bool ValueObject::onMethodCall(Environment& env, uint32_t methodNameSymbolId,  ValueSpan args, Value& ret) {

        // ----- User defined methods first ----
        if (!env.isByteCodeRunning() ) {
            FunctionMap::ScriptFunction* sf;
            // // if (Globals::gCurEnv)
            {
                sf = getScriptMethod(methodNameSymbolId);
                if (sf) {

                    const size_t totalArgs = args.size() + 1;
                    if (totalArgs <= 12) {
                        Value newArgsStack[12];
                        newArgsStack[0] = Value(this);
                        for (size_t i = 0; i < args.size(); ++i) {
                            newArgsStack[i + 1] = args[i];
                        }
                        ret = FunctionMap::CallScriptFunction(env, sf, ValueSpan(newArgsStack, totalArgs));
                    }
                    else {
                        ValueVector fallbackArgs;
                        fallbackArgs.reserve(totalArgs);
                        fallbackArgs.push_back(Value(this));
                        fallbackArgs.insert(fallbackArgs.end(), args.begin(), args.end());

                        ret = FunctionMap::CallScriptFunction(env, sf, fallbackArgs);
                    }

                    return true;
                }

            }
        }

        // ------ Base methods ----------

        // new Trampolin :D
        if (const auto* prop = FindUserObjectProperty(TypeValueObject, methodNameSymbolId)) {
            if (prop->mCallback) return prop->mCallback(this, args, ret);
        }


/*        if (methodNameSymbolId == sSetClassNameMethodId) {
            if (args.size() != 1 || !args[0].isString()) {
                Tools::errorf("Usage: setClassName string ClassName\n");
                ret = NumberNullValue;
                return true;
            }
            mClassName = args[0].getString();
            ret = Value(1);
            return true;
        }
        else if (methodNameSymbolId == sGetClassNameMethodId) {
            ret = Value(mClassName);
            return true;
        }
        else
*/
        // if (methodNameSymbolId == sDumpMethodId) {
        //     Dump();
        //
        //     ret = Value(1);
        //     return true;
        // }
        // else if (methodNameSymbolId == sToStringMethodId) {
        //     ret = Value(toString());
        //     return true;
        // }
        // -------- isScriptMethod ----
        // else if (methodNameSymbolId == sIsMethodId) {
        //     if (args.size() != 1 || !args[0].isString()) {
        //         Tools::errorf("Usage: isScriptMethod string MethodName\n");
        //         ret = NumberNullValue;
        //         return true;
        //     }
        //     uint32_t loopupSymbol = SymbolTable::insert(args[0].getStringRef());
        //     if (getScriptMethod(loopupSymbol) != nullptr) {
        //         ret = Value(1);
        //     } else {
        //         ret = NumberNullValue;
        //     }
        //     return true;
        // }

        // // ----------- getType ---------------
        // else if (methodNameSymbolId == sGetTypeId) {
        //     if (args.size() != 0 ) {
        //         Tools::errorf("return the type id. Usage: getType\n");
        //     }
        //     ret = Value(mType);
        //     return true;
        // }

        // // ----------- idField ---------------
        // else if (methodNameSymbolId == sIsFieldId) {
        //     if (args.size() != 1 || !args[0].isString() ) {
        //         Tools::errorf("Usage: isField \"fieldname\" \n");
        //         return true;
        //     }
        //     uint32_t fieldId = SymbolTable::insert(args[0].getStringRef());
        //     Value* result =getDynamicFieldPtr(fieldId);
        //     ret = Value(result != nullptr);
        //     return true;
        // }
        // ----------- setField ---------------
        // else if (methodNameSymbolId == sSetFieldId) {
        //     if (args.size() != 2  || !args[0].isString() ) {
        //         Tools::errorf("set a field by fieldname Usage: \"fieldname\" value\n");
        //         ret = NumberNullValue;
        //         return true;
        //     }
        //     std::string fieldName = args[0].getStringRef();
        //     // FIXME Syntax13
        //     if (mValidateFieldName && !Syntax13::isValidVariableName(fieldName)) {
        //         Tools::warnf("Field `%s` is not a valid variable name\n", fieldName.c_str());
        //         ret = NumberNullValue;
        //         return true;
        //     }
        //     uint32_t fieldId = SymbolTable::insert(fieldName);
        //     Value* pre = getDynamicFieldPtr(fieldId);
        //     Value post = args[1];
        //     if (pre && pre->isObjectPointer())  pre->asPointerObject()->setAssigned(false);
        //     if (onSetField(fieldId, post))  {
        //         if (post.isObjectPointer()) post.asPointerObject()->setAssigned(true);
        //         ret = Value(post);
        //     } else {
        //         ret = NumberNullValue;
        //     }
        //     return true;
        // }
        // ----------- getField ---------------
        // else if (methodNameSymbolId == sGetFieldId) {
        //     if (args.size() != 1   ) {
        //         Tools::errorf("get a field value by fieldname Usage: \"fieldname\" OR index od dynamic field\n");
        //         ret = NumberNullValue;
        //         return true;
        //     }
        //     Value* valPtr = nullptr;
        //     if (args[0].isString()) {
        //         // valPtr = getDynamicFieldPtr(SymbolTable::insert(args[0].getStringRef()));
        //         if (onGetField(SymbolTable::insert(args[0].getStringRef()),ret))
        //             return true;
        //     } else {
        //         valPtr = getDynamicFieldPtrByIndex(args[0].getUInt());
        //     }
        //
        //     if (valPtr) {
        //         ret = *valPtr;
        //     } else {
        //         Tools::warnf("Field %s not found.\n", args[0].toString().c_str());
        //     }
        //     return true;
        // }
        // ----------- getFieldname ----------------
        // else if (methodNameSymbolId == sGetFieldNameId) {
        //     if (args.size() != 1   ) {
        //         Tools::errorf("get a dynamic field name by index \n");
        //         ret = NumberNullValue;
        //         return true;
        //     }
        //     uint32_t index = 0;
        //     if (SymbolIdByIndex(args[0].getUInt(), index) ) {
        //         ret = Value( SymbolTable::getName(index) );
        //     } else {
        //         Tools::warnf("Dynamic Field %s not found.\n", args[0].toString().c_str());
        //     }
        //     return true;
        // }

        // // ----------- getFieldCount ---------------
        // else if (methodNameSymbolId == sGetFieldCountId) {
        //     if (args.size() != 0  ) {
        //         Tools::warnf("getFieldCount - should not get parameter - get the dynamic field count.\n");
        //     }
        //     ret = Value(static_cast<int32_t> (mDynamicFieldValues.size()));
        //     return true;
        // }
        // // ----------- GetAssigned ---------------
        // else if (methodNameSymbolId == sGetAssignedId) {
        //     ret = Value(mAssigned);
        //     return true;
        // }
        // // ----------- clone ---------------
        // else if (methodNameSymbolId == sClone) {
        //     if (!mSupportClone) {
        //         Tools::warnf("clone is not supported by class %s\n", mObjectTypeName.c_str());
        //         return true;
        //     }
        //     ret = this->clone();
        //     return true;
        // }



        Tools::errorf("Runtime Error: %s Method %s not found.\n",mObjectTypeName.c_str(), SymbolTable::getName(methodNameSymbolId).c_str());
        return false;
    }

    // -------------------------------------------------------------------------
    bool ValueObject::onGetField(uint32_t fieldSymbolId, Value& ret) {
        Value* valPtr = getDynamicFieldPtr(fieldSymbolId);
        if (valPtr) {
            ret = *valPtr;
            return true;
        }

        // Tools::errorf("Runtime Error GetField: Field %s not found.\n",SymbolTable::getName(fieldSymbolId).c_str());
        return false;
    }
    // -------------------------------------------------------------------------

    Value* ValueObject::onGetFieldPtr(uint32_t fieldSymbolId ) {
        Value* valPtr = getDynamicFieldPtr(fieldSymbolId);
        if (valPtr) {
            return valPtr;
        }
        else if (mAutoCreateDynamicFields ) {
            insertUpdateDynamicField(fieldSymbolId, NumberNullValue);
            return  getDynamicFieldPtr(fieldSymbolId);
        }
        Tools::errorf("Runtime Error: Field %s not found.\n",SymbolTable::getName(fieldSymbolId).c_str());

        return nullptr;

    }
    // -------------------------------------------------------------------------
    bool ValueObject::onSetField(uint32_t fieldSymbolId, const Value& value) {
        Value* valPtr = onGetFieldPtr(fieldSymbolId);
        if (valPtr) {
            *valPtr = value;
            return true;
        }
        return false;
    }

    bool  ValueObject::addDynamicField(const std::string & fieldName, const Value& value) {
        // FIXME Syntax13
        if (mValidateFieldName &&  !Syntax13::isValidVariableName(fieldName)) return false;
        uint32_t id = SymbolTable::insert(fieldName);
        insertUpdateDynamicField(id, value);
        return true;
    }
    // -------------------------------------------------------------------------
    bool ValueObject::cloneBase(ValueObject* theClone) {
        if (! mSupportClone ){
            Tools::errorf("Cloning call but not set mSupportClone!\n");
            return false;
        }
        theClone->mClassName = this->mClassName;

        theClone->mMethodMap = this->mMethodMap;
        theClone->mDynmaicFieldIndex = this->mDynmaicFieldIndex;
        theClone->mDynamicFieldValues.reserve(this->mDynamicFieldValues.size());
        for (const auto& valuePtr : this->mDynamicFieldValues) {
            if (valuePtr) {
                theClone->mDynamicFieldValues.push_back(std::make_unique<Value>(*valuePtr));
            } else {
                theClone->mDynamicFieldValues.push_back(nullptr);
            }
        }

        return true;
    }


}
