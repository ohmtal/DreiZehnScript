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
#include "FunctionMap.h"
#include "Environment.h"
#include "GarbageCollection.h"

#include <syntax13/Syntax13.h>
#include "templates/Trampolin.h"

namespace DreiZehn {

    // -------------------------------------------------------------------------
    // -------------------------------------------------------------------------
    enum class ValueObjectError: U8 {
        MethodNotFound,
        FieldNotFound,
        CallError,
    };

    // static COLD_NOINLINE void
    COLD_NOINLINE_STATIC_VOID throw_ValueObjectError(const ValueObject* obj, ValueObjectError type, U32 symbolId) {
        const char* symName = SymbolTable::getName(symbolId).c_str();
        const char* typeName = obj ? obj->mObjectTypeName.c_str() : "Null";
        switch (type){
            case ValueObjectError::MethodNotFound:
                Tools::errorf("Object: %s Method %s not found.\n",typeName, symName);
                break;
            case ValueObjectError::FieldNotFound:
                Tools::errorf("Object: %s Field %s not found.\n\n",typeName, symName);
                break;
            case ValueObjectError::CallError:
                Tools::errorf("Object: %s method %s failed!\n\n",typeName, symName);
                break;
        }
    }

    // -------------------------------------------------------------------------
    int RegisterUserObjectType(std::string typeName) {
        if (gUserObjectDefintions.size()==0) gUserObjectDefintions.push_back({});
        int resultId = static_cast<int>(gUserObjectDefintions.size());
        gUserObjectDefintions.push_back({typeName});
        std::string typeIdent = "Type";
        typeIdent = typeIdent + typeName;
        FunctionMap::RegisterConstants(typeIdent, resultId);
        return resultId;
    }

    const char* GetObjectTypeNameByTypeId(int typeId) {
        if (typeId >= gUserObjectDefintions.size()) return "";
        return gUserObjectDefintions[typeId].mName.c_str();
    }

    const char* GetObjectTypeName(ValueObject* object) {
        if (!object) return "";
        return GetObjectTypeNameByTypeId(object->mType);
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

    // // const uint32_t UserObjectDefintion::fetchBySymbol(uint32_t symbolId, ValueObjectProperty* property)
    // // {
    // //     uint32_t last = 0;
    // //     for(size_t i = 0; i < mProperties.size(); i++) {
    // //         last = mProperties[i].mSymbolId;
    // //         if (last  == symbolId) {
    // //             property = &mProperties[i];
    // //             return static_cast<uint32_t>(i);
    // //         }
    // //         if (last > symbolId) {
    // //             property = nullptr;
    // //             return 0;
    // //         }
    // //     }
    // // }


    void UserObjectDefintion::sortProperties() {
        std::sort(mProperties.begin(), mProperties.end(),
                  [](const ValueObjectProperty& a, const ValueObjectProperty& b) {
                      return a.mSymbolId < b.mSymbolId;
                  });
    }

    // -------------------------------------------------------------------------
    void ValueObjectProperty::RegisterAtType(int valueObjectTypeId) {
        assert(valueObjectTypeId < gUserObjectDefintions.size() && "register Object Property failed on unknown valueObjectTypeId");
        gUserObjectDefintions[valueObjectTypeId].addProperty(*this);
    }
    // static COLD_NOINLINE void
    COLD_NOINLINE_STATIC_VOID throw_ParameterError(const ValueObjectProperty* prop) {
        auto methodProp = prop->asMethod();if (!methodProp) return ;
        Tools::errorf("Method %s parameter error. min:%d max:%d\n%s\n", prop->getName().c_str()
            ,methodProp->mMinParams, methodProp->mMaxParams, prop->getHelp().c_str());

    }

    bool ValueObjectProperty::ValidateArgs( ValueSpan args) {
        auto methodProp = asMethod(); if (!methodProp) return false;
        if (args.size() < methodProp->mMinParams || args.size() > methodProp->mMaxParams) [[unlikely]] {
            throw_ParameterError(this);
            return false;
        }
        return true;
    }
    // -------------------------------------------------------------------------
    const std::string& ValueObjectProperty::getName() const {
        return SymbolTable::getName(mSymbolId);
    }
    const std::string& ValueObjectProperty::getHelp() const {
        return StringTable::get(mHelpId);
    }
    // -------------------------------------------------------------------------
    int ValueObjectProperty::callMethod(ValueObject* object,
                        uint32_t symbolId, ValueSpan args, Value& ret) {
        if (this->mSymbolId != symbolId) return 0;
        if ( !ValidateArgs(args) ) return -1;

        auto methodProp = asMethod(); if (!methodProp) return -3;

        if (!methodProp->mCallback ) return -2;
        bool success = (methodProp->mCallback)(object, args, ret);
        if (!success) [[unlikely]] {
            throw_ValueObjectError(object,ValueObjectError::CallError,symbolId);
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
                // if (val && val->isObjectPointer()) val->asPointerObject()->setAssigned(false);
                if (val) val->Release();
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
        // if (pre && pre->isObjectPointer())  pre->asPointerObject()->setAssigned(false);
        if ( pre )  pre->Release();
        if (onSetField(fieldId, value))  {
            // if (value.isObjectPointer()) value.asPointerObject()->setAssigned(true);
            value.Assign();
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
        if ( gUserObjectDefintions.size() == 0) gUserObjectDefintions.push_back({"TypeValueObject"});
        else gUserObjectDefintions[0] = {"TypeValueObject"};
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
    Value* ValueObject::insertUpdateDynamicField(uint32_t fieldSymbolId, const Value& value) {
        auto it = mDynmaicFieldIndex.find(fieldSymbolId);
        if (it == mDynmaicFieldIndex.end()) {
            auto ptr = std::make_unique<Value>(value);
            Value* rawPtr = ptr.get();
            mDynamicFieldValues.push_back(std::move(ptr));
            mDynmaicFieldIndex.emplace(fieldSymbolId, mDynamicFieldValues.size() - 1);
            return rawPtr;
        } else {
            Value* rawPtr = mDynamicFieldValues[it->second].get();
            *rawPtr = value;
            return rawPtr;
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

    // static COLD_NOINLINE void
    COLD_NOINLINE_STATIC_VOID throw_FieldIndexOutOfBounds(ValueObject* obj, size_t index) {
            Tools::warnf("Array index: %zu out of bounds (%zu).\n", index, obj->mDynamicFieldValues.size());
    }

    Value* ValueObject::getDynamicFieldPtrByIndex(size_t index) {
        if (index >= mDynamicFieldValues.size()) [[unlikely]] {
            // Tools::warnf("Array index: %zu out of bounds (%zu).\n", index, mDynamicFieldValues.size());
            throw_FieldIndexOutOfBounds(this,index);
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
            // NOTE 1.0 => also cache nullptr
            // // // if (sf)
            mMethodMap[methodId] = sf;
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



        if (mType > 0 && mType < gUserObjectDefintions.size() && gUserObjectDefintions[mType].mProperties.size() > 0) {
            Tools::printf(" ----- %s Class Methods and Fields ----- \n", gUserObjectDefintions[mType].mName.c_str());
            for (int i = 0; i < gUserObjectDefintions[mType].mProperties.size(); i++) {
                // auto methodProp = gUserObjectDefintions[mType].mProperties[i].asMethod();
                bool isMethod = gUserObjectDefintions[mType].mProperties[i].isMethod();
                if (isMethod) {
                    Tools::printf(" %s%s  :: %s\n",
                                  "->",
                                  gUserObjectDefintions[mType].mProperties[i].getName().c_str(),
                                  gUserObjectDefintions[mType].mProperties[i].getHelp().c_str()

                    );
                } else {
                    Value val = NumberNullValue;
                    onGetField(gUserObjectDefintions[mType].mProperties[i].mSymbolId, val);
                    Tools::printf(" %s%s  :: %s  =  %s\n",
                                  ".",
                                  gUserObjectDefintions[mType].mProperties[i].getName().c_str(),
                                  gUserObjectDefintions[mType].mProperties[i].getHelp().c_str(),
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
                if (method) {
                    Tools::printf("  ->%s\n"
                    , SymbolTable::getName(key).c_str()
                    );
                }
            }
        }
    }
    // -------------------------------------------------------------------------
    const ValueObjectProperty* ValueObject::loopupValueObjectProperty(uint32_t symId) {
        if (const auto* prop = FindUserObjectProperty(mType, symId)) {
            return prop;
        }
        if (const auto* prop = FindUserObjectProperty(TypeValueObject, symId)) {
            return prop;
        }
        return nullptr;
    }
    // -------------------------------------------------------------------------
    // for methods!
    const ValueObjectProperty* ValueObject::loopupValueObjectProperty(Environment& env, uint32_t symId) {
            this->mEnvPtr = &env; // setup env
            return loopupValueObjectProperty(symId);
    }
    // -------------------------------------------------------------------------
    const AssignCallBack ValueObject::lookupMethodAssignCallBack(Environment& env, uint32_t symId){
        const ValueObjectProperty* prop = loopupValueObjectProperty(env,symId);
        if (prop) {
            auto methodProp = prop->asMethod(); if (!methodProp) return nullptr;
            return methodProp->mAssignCallback;
        }
        return nullptr;
    }
    Value* ValueObject::onMethodCallGetAssignPtr(Environment& env,uint32_t methodNameSymbolId,  ValueSpan args) {
        auto cb = lookupMethodAssignCallBack(env,methodNameSymbolId);
        if (cb) {
            return cb(this,args);
        }
        return nullptr;
    }

    // -------------------------------------------------------------------------
    // Cached on onMethodCall
    // -------------------------------------------------------------------------
    bool ValueObject::onMethodCall(Environment& env, uint32_t methodNameSymbolId, ValueSpan args,
                                   Value& ret, MethodCache& cache)
    {
        if (cache.objectType == mType && cache.methodNameSymbolId == methodNameSymbolId) {
            if (cache.vop) {
                if (const auto* method = cache.vop->asMethod(); method && method->mCallback) {
                    this->mEnvPtr = &env;
                    return method->mCallback(this, args, ret);
                }
            }
            if (cache.sf) {
                ret = FunctionMap::CallScriptMethod(env, this, cache.sf, args);
                return true;
            }
            return false;
        }

        cache.methodNameSymbolId = methodNameSymbolId;
        cache.objectType = mType;
        cache.sf  = nullptr;
        cache.vop = nullptr;

        // ----- User defined methods first ----
        if (!env.isByteCodeRunning()) {
            if (auto* sf = getScriptMethod(methodNameSymbolId)) {
                cache.sf = sf;
                ret = FunctionMap::CallScriptMethod(env, this, sf, args);
                return true;
            }
        }

        // ------ Base methods ----------
        if (auto* vop = loopupValueObjectProperty(env, methodNameSymbolId)) {
            cache.vop = vop;
            if (const auto* method = vop->asMethod(); method && method->mCallback) {
                return method->mCallback(this, args, ret);
            }
        }

        throw_ValueObjectError(this, ValueObjectError::MethodNotFound, methodNameSymbolId);
        return false;
    }

    // // bool ValueObject::onMethodCall(Environment& env, uint32_t methodNameSymbolId,  ValueSpan args
    // //         , Value& ret,  MethodCache& cache )
    // // {
    // //     if (cache.objectType == mType && cache.methodNameSymbolId == methodNameSymbolId) {
    // //         if (cache.vop && cache.vop->mCallback) {
    // //             return cache.vop->mCallback(this, args, ret);
    // //         }
    // //         if (cache.sf) {
    // //             ret = FunctionMap::CallScriptMethod(env,this,cache.sf,args);
    // //             return true;
    // //         }
    // //         return false;
    // //     }
    // //
    // //     cache.methodNameSymbolId = methodNameSymbolId;
    // //     cache.objectType = mType;
    // //     cache.sf  = nullptr;
    // //     cache.vop = nullptr;
    // //
    // //     // ----- User defined methods first ----
    // //     // byteCode call it directly!
    // //     if (!env.isByteCodeRunning() ) {
    // //         FunctionMap::ScriptFunction* sf;
    // //         sf = getScriptMethod(methodNameSymbolId);
    // //         cache.sf  = sf;
    // //         if (sf) {
    // //             ret = FunctionMap::CallScriptMethod(env,this,sf,args);
    // //             return true;
    // //         }
    // //     }
    // //     // ------ Base methods ----------
    // //     auto vop = loopupValueObjectProperty(env,methodNameSymbolId);
    // //     cache.vop = vop;
    // //     if (vop->mCallback) return vop->mCallback(this, args, ret);
    // //
    // //     throw_ValueObjectError(this,ValueObjectError::MethodNotFound, methodNameSymbolId);
    // //     return false;
    // //
    // // }


    bool ValueObject::onMethodCall(Environment& env, uint32_t methodNameSymbolId,  ValueSpan args, Value& ret) {
        // ----- User defined methods first ----
        // byteCode call it directly!
        if (!env.isByteCodeRunning() ) {
            FunctionMap::ScriptFunction* sf;
            sf = getScriptMethod(methodNameSymbolId);
            if (sf) {
                ret = FunctionMap::CallScriptMethod(env,this,sf,args);
                return true;
            }
        }

        // ------ Base methods ----------
        if (auto* vop = loopupValueObjectProperty(env, methodNameSymbolId)) {
            if (const auto* method = vop->asMethod(); method && method->mCallback) {
                return method->mCallback(this, args, ret);
            }
        }
        throw_ValueObjectError(this,ValueObjectError::MethodNotFound, methodNameSymbolId);
        return false;
    }

    // -------------------------------------------------------------------------
    // TODO add ObjectProperyCache& cache
    bool ValueObject::onGetField(uint32_t fieldSymbolId, Value& ret) {

        // new Trampolin :D
        if (const auto* prop = FindUserObjectProperty(mType, fieldSymbolId)) {
            auto fieldProp = prop->asField();
            if (fieldProp && fieldProp->mGetFieldCallback) {
                return fieldProp->mGetFieldCallback(this,ret);
            }
        }

        if (mDisableDynamicFieldReadWrite) [[unlikely]] return false;
        Value* valPtr = getDynamicFieldPtr(fieldSymbolId);
        if (valPtr) {
            ret = *valPtr;
            return true;
        }
        else if (mAutoCreateDynamicFields ) {
            ret = *insertUpdateDynamicField(fieldSymbolId, NumberNullValue);
            return  true;
        }


        return false;
    }
    // -------------------------------------------------------------------------
    bool ValueObject::onSetField(uint32_t fieldSymbolId, const Value& value) {
        // new Trampolin :D
        if (const auto* prop = FindUserObjectProperty(mType, fieldSymbolId)) {
            auto fieldProp = prop->asField();
            if (fieldProp && fieldProp->mSetFieldCallback) {
                return fieldProp->mSetFieldCallback(this,value);
            }
        }

        if (mDisableDynamicFieldReadWrite) [[unlikely]] return false;
        Value* valPtr = getDynamicFieldPtr(fieldSymbolId);
        if (valPtr) {
            *valPtr = value;
            return true;
        }
        else if (mAutoCreateDynamicFields ) {
            (void)insertUpdateDynamicField(fieldSymbolId, value);
            return true;
        }
        throw_ValueObjectError(this,ValueObjectError::FieldNotFound,fieldSymbolId);
        return false;
    }

    // -------------------------------------------------------------------------
    // Cached Versions:
    // -------------------------------------------------------------------------
    bool ValueObject::onGetField(uint32_t fieldSymbolId, Value& ret, ObjectFieldCache& cache) {
        if (cache.kind == FieldCacheKind::DynamicInstance && cache.data.dynamic.obj == this) {
            ret = *cache.data.dynamic.fieldPtr;
            return true;
        }

        if (cache.kind == FieldCacheKind::NativeProperty && cache.data.native.objectType == mType) {
            if (const auto* fieldProp = cache.data.native.vop->asField(); fieldProp && fieldProp->mGetFieldCallback) {
                return fieldProp->mGetFieldCallback(this, ret);
            }
            return false;
        }

        if (const auto* prop = FindUserObjectProperty(mType, fieldSymbolId)) {
            cache.kind = FieldCacheKind::NativeProperty;
            cache.data.native.objectType = mType;
            cache.data.native.vop = prop;

            if (const auto* fieldProp = prop->asField(); fieldProp && fieldProp->mGetFieldCallback) {
                return fieldProp->mGetFieldCallback(this, ret);
            }
            return false;
        }

        if (mDisableDynamicFieldReadWrite) [[unlikely]] return false;

        Value* valPtr = getDynamicFieldPtr(fieldSymbolId);
        if (!valPtr && mAutoCreateDynamicFields) {
            valPtr = insertUpdateDynamicField(fieldSymbolId, NumberNullValue);
        }

        if (valPtr) {
            cache.kind = FieldCacheKind::DynamicInstance;
            cache.data.dynamic.obj = this;
            cache.data.dynamic.fieldPtr = valPtr;
            ret = *valPtr;
            return true;
        }

        return false;
    }

    // -------------------------------------------------------------------------
    Value* ValueObject::onGetFieldPtr( uint32_t fieldSymbolId,
                                      ObjectFieldCache& cache)
    {
        if (cache.kind == FieldCacheKind::DynamicInstance && cache.data.dynamic.obj == this) {
            return cache.data.dynamic.fieldPtr;
        }

        if (cache.kind == FieldCacheKind::NativeProperty && cache.data.native.objectType == mType) {
            if (const auto* field = cache.data.native.vop->asField(); field && field->mGetFieldPtrCallback) {
                return field->mGetFieldPtrCallback(this);
            }
            return nullptr;
        }

        if (const auto* prop = FindUserObjectProperty(mType, fieldSymbolId)) {
            cache.kind = FieldCacheKind::NativeProperty;
            cache.data.native.objectType = mType;
            cache.data.native.vop = prop;

            if (const auto* field = prop->asField(); field && field->mGetFieldPtrCallback) {
                return field->mGetFieldPtrCallback(this);
            }
            return nullptr;
        }

        if (mDisableDynamicFieldReadWrite) [[unlikely]] return nullptr;

        Value* valPtr = getDynamicFieldPtr(fieldSymbolId);
        if (!valPtr && mAutoCreateDynamicFields) {
            valPtr = insertUpdateDynamicField(fieldSymbolId, NumberNullValue);
        }

        if (valPtr) {
            cache.kind = FieldCacheKind::DynamicInstance;
            cache.data.dynamic.obj = this;
            cache.data.dynamic.fieldPtr = valPtr;
            return valPtr;
        }

        return nullptr;
    }
    // -------------------------------------------------------------------------
    bool ValueObject::onSetField(uint32_t fieldSymbolId, const Value& value, ObjectFieldCache& cache) {
        if (cache.kind == FieldCacheKind::DynamicInstance && cache.data.dynamic.obj == this) {
            *cache.data.dynamic.fieldPtr = value;
            return true;
        }

        if (cache.kind == FieldCacheKind::NativeProperty && cache.data.native.objectType == mType) {
            if (const auto* fieldProp = cache.data.native.vop->asField(); fieldProp && fieldProp->mSetFieldCallback) {
                return fieldProp->mSetFieldCallback(this, value);
            }
            return false;
        }

        if (const auto* prop = FindUserObjectProperty(mType, fieldSymbolId)) {
            cache.kind = FieldCacheKind::NativeProperty;
            cache.data.native.objectType = mType;
            cache.data.native.vop = prop;

            if (const auto* fieldProp = prop->asField(); fieldProp && fieldProp->mSetFieldCallback) {
                return fieldProp->mSetFieldCallback(this, value);
            }
            return false;
        }

        if (mDisableDynamicFieldReadWrite) [[unlikely]] return false;

        Value* valPtr = getDynamicFieldPtr(fieldSymbolId);
        if (valPtr) {
            *valPtr = value;
        } else if (mAutoCreateDynamicFields) {
            valPtr = insertUpdateDynamicField(fieldSymbolId, value);
        } else {
            throw_ValueObjectError(this, ValueObjectError::FieldNotFound, fieldSymbolId);
            return false;
        }

        cache.kind = FieldCacheKind::DynamicInstance;
        cache.data.dynamic.obj = this;
        cache.data.dynamic.fieldPtr = valPtr;
        return true;
    }

    // -------------------------------------------------------------------------
    // -------------------------------------------------------------------------


    bool  ValueObject::addDynamicField(const std::string & fieldName, const Value& value) {
        // FIXME Syntax13
        if (mValidateFieldName &&  !Syntax13::isValidVariableName(fieldName)) return false;
        uint32_t id = SymbolTable::insert(fieldName);
        (void)insertUpdateDynamicField(id, value);
        return true;
    }
    // -------------------------------------------------------------------------
    // static COLD_NOINLINE void
    COLD_NOINLINE_STATIC_VOID throw_CloneNotSupported(ValueObject* obj) {
        const char* typeName = obj ? obj->mObjectTypeName.c_str() : "Null";
        Tools::errorf("Object: %s does not support cloning.\n",typeName);
    }
    bool ValueObject::cloneBase(ValueObject* theClone) {
        if (! mSupportClone ) [[unlikely]]{
            throw_CloneNotSupported(this);
            // Tools::errorf("Cloning call but not set mSupportClone!\n");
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
