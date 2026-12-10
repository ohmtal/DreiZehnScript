//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#pragma once

#include <string>
#include <algorithm>
#include <iostream>
#include <span>
#include <memory>
#include <functional>
#include "toolbox/Tools.h"
#include "toolbox/SymbolTable.h"
#include "core/Types.h"

#include "templates/BaseTypeTraits.h"

namespace DreiZehn{
class Value;
namespace FunctionMap{ struct  ScriptFunction; using CallBack = std::function< bool ( ValueSpan, Value& )>; }


// =============================================================================
// --- RegisterUserObjectType ---
// =============================================================================
struct ValueObject;
class Environment;
int RegisterUserObjectType(std::string typeName);
const char* GetObjectTypeName(ValueObject* object);

// =============================================================================
// --- UserObjectDefintion ---
// =============================================================================
struct ValueObjectProperty;
//NOTE: use:
//          const ValueObjectProperty* FindUserObjectProperty(int typeID, uint32_t symbolId)
// for fast query!
struct UserObjectDefintion {
    std::string mName;
    std::vector<ValueObjectProperty> mProperties;

    void addProperty(const ValueObjectProperty& prop);
    void addProperty(ValueObjectProperty&& prop);
    const ValueObjectProperty* findBySymbol(uint32_t symbolId) const;
private:
    void sortProperties();
};

inline int gLastValueObjectType = 0;
inline std::unordered_map <int,UserObjectDefintion> gUserObjectTypes;

// =============================================================================
// --- ValueObject ---
// =============================================================================
inline const int TypeValueObject =  0; // must be 0! it's not a normal object
// RegisterUserObjectType("ValueObject");


struct ValueObject {
    int mType;
    int mAssigned = 0;
    uint64_t mCreationTime = 0;

    bool mSupportClone = false; // you need to add a clone override to your class (see also struct)
    bool mAutoCreateDynamicFields = true; // you can deny autocreate (see also struct)

    std::string mClassName = "";

    // TODO can be removed on cleanup
    // static inline uint32_t sSetClassNameMethodId = SymbolTable::insert("setClassName");
    // static inline uint32_t sGetClassNameMethodId = SymbolTable::insert("getClassName");
    // static inline uint32_t sDumpMethodId = SymbolTable::insert("dump");
    // static inline uint32_t sToStringMethodId = SymbolTable::insert("toString");
    // static inline uint32_t sIsMethodId = SymbolTable::insert("isScriptMethod");
    // static inline uint32_t sGetTypeId = SymbolTable::insert("getType");
    // static inline uint32_t sIsFieldId = SymbolTable::insert("isField");
    // static inline uint32_t sSetFieldId = SymbolTable::insert("setField");
    // static inline uint32_t sGetFieldId = SymbolTable::insert("getField");
    // static inline uint32_t sGetFieldNameId = SymbolTable::insert("getFieldName");
    // static inline uint32_t sGetFieldCountId = SymbolTable::insert("getFieldCount");
    // static inline uint32_t sGetAssignedId = SymbolTable::insert("getAssigned");
    // static inline uint32_t sClone = SymbolTable::insert("clone");

    // cache the type name for user methods
    std::string mObjectTypeName = "";

    std::unordered_map<uint32_t, FunctionMap::ScriptFunction* > mMethodMap;

    std::vector<std::unique_ptr<Value>> mDynamicFieldValues;
    std::unordered_map<uint32_t, size_t > mDynmaicFieldIndex;
    bool mValidateFieldName = true;

    FunctionMap::ScriptFunction* getScriptMethod(uint32_t methodId) ;

    // virtual ~ValueObject() = default;
    virtual ~ValueObject();

    void insertUpdateDynamicField(uint32_t fieldSymbolId, const Value& value);
    Value* getDynamicFieldPtr(uint32_t fieldSymbolId);
    size_t getDynamicFieldCount();
    Value* getDynamicFieldPtrByIndex(size_t index);
    bool   SymbolIdByIndex(size_t index, uint32_t& symbolId);

    virtual bool onGetField(uint32_t fieldSymbolId, Value& ret);
    virtual Value* onGetFieldPtr(uint32_t fieldSymbolId);
    virtual bool onSetField(uint32_t fieldSymbolId, const Value& value);

    // this does not check for insert allowed!
    bool addDynamicField(const std::string & fieldName, const Value& value);

    virtual bool onMethodCall(Environment& env, uint32_t methodNameSymbolId,  ValueSpan args, Value& ret);
    virtual Value* onMethodCallGetAssignPtr(uint32_t methodNameSymbolId,  ValueSpan args);

    virtual inline size_t onGetArraySize() {
        return 0;
    }

    // for trampoline parent check
    virtual inline bool isA(int type) {
        return type == mType || type == 0;
    }


    // .... array by integer index ....
    virtual inline Value* onGetArrayIndexPtr(size_t arrayIndex) {
        Tools::warnf("%s does not support array getter by index key: %zu.\n", GetObjectTypeName(this), arrayIndex);
        return nullptr;
    }

    // .... array by string key ....
    virtual inline Value* onGetArrayByStringSymId(uint32_t symId) {
        Tools::warnf("%s does not support array getter by string key: %s.\n", GetObjectTypeName(this), SymbolTable::getName(symId).c_str());
        return nullptr;
    }

    virtual std::string toString();

    virtual ValueObject* clone() {
        return nullptr;
    }
    bool cloneBase(ValueObject* theClone);


    static void RegisterSymbols();

    // garbage collection control
    inline void setAssigned(bool v) {
        mAssigned += v ? 1 : -1;
    }

    virtual void Dump();

    const int getType() const;
    const int getAssigned() const;
private:
    ValueObject* setClassName(const std::string& name);
    const std::string& getClassName() const;
    const bool isScriptMethod(const std::string& methodName) ;
    bool isField(const std::string& name);
    Value setField(const std::string& name,const Value& value);
     Value* getField(const Value& searchVal);
    const std::string& getFieldName(U32 index);
    U32 getFieldCount();

protected:
    ValueObject(int t);
};


// Trampolin
template<>
struct UserObjectTraits<ValueObject> {
    static int getTypeID() { return TypeValueObject; }
};


// =============================================================================
// --- ValueObjectProperty, UserObjectDefintion  ---
// =============================================================================


using MethodCallBack = std::function< bool ( ValueObject* object,ValueSpan, Value& )>;
using AssignCallBack = std::function<Value*(ValueObject* self, ValueSpan args)>;

using FieldGetCallBack = std::function<bool(ValueObject* self, Value& ret)>;
using FieldSetCallBack = std::function<bool(ValueObject* self, const Value& val)>;
using FieldPtrCallBack = std::function<Value*(ValueObject* self)>;

struct ValueObjectProperty {
    uint32_t mSymbolId = 0;
    bool mIsMethod = true;
    std::string mName;
    std::string mHelp;
    uint32_t mMinParams = 0;
    uint32_t mMaxParams = 0;
    MethodCallBack mCallback = nullptr;
    AssignCallBack mAssignCallback = nullptr;

    // new field properties:
    bool mIsReadOnly = false;
    FieldGetCallBack mGetFieldCallback = nullptr;
    FieldSetCallBack mSetFieldCallback = nullptr;
    FieldPtrCallBack mGetFieldPtrCallback = nullptr;

    /// Static
    ValueObjectProperty(){}

    // Method
    ValueObjectProperty(std::string name,  uint32_t minParams, uint32_t maxParams
        , std::string help, int valueObjectTypeId, MethodCallBack cb = 0 )
    : mIsMethod(true),mName(name),  mHelp(help), mMinParams(minParams), mMaxParams(maxParams) {
        mSymbolId = SymbolTable::insert(name);
        if (valueObjectTypeId > 0) RegisterAtType(valueObjectTypeId);
        mCallback = cb;
    }

    // Field
    ValueObjectProperty(std::string name,  std::string help , int valueObjectTypeId )
    : mIsMethod(false),mName(name),  mHelp(help), mMinParams(0), mMaxParams(0) {
        mSymbolId = SymbolTable::insert(name);
        if (valueObjectTypeId > 0) RegisterAtType(valueObjectTypeId);
    }

    inline void RegisterAtType(int valueObjectTypeId) {
        auto it = gUserObjectTypes.find(valueObjectTypeId);
        if (it != gUserObjectTypes.end()) {
            it->second.addProperty(*this);
            return;
        }
       assert(false && "register Object Property failed on unknown valueObjectTypeId");
    }
    // inline void RegisterAtType(int valueObjectTypeId) {
    //     auto it = gUserObjectTypes.find(valueObjectTypeId);
    //     if (it != gUserObjectTypes.end()) {
    //         it->second.mProperties.push_back(*this);
    //     }
    //     assert(true && "registerObjectProperty impossible on unknown valueObjectTypeId");
    // }


    bool ValidateArgs( ValueSpan args);
    // -------------------------------------------------------------------------
    // like ValidateArgs but also check the symbolId
    // NOTE return 1 on success 0 = no match = -1 == param error
    inline int matchMethod(uint32_t symbolId, ValueSpan args) {
        if (this->mSymbolId != symbolId) return 0;
        if ( !ValidateArgs(args) ) return -1;
        return 1;
    }
    inline bool matchField(uint32_t symbolId) {
        if (this->mSymbolId != symbolId) return false;
        return true;
    }

    // return values:
    // -0 symbolId does not match
    // -1 args size does not match
    // -2 no callback set
    // -3 callback returned false
    //  1 success
    int callMethod(ValueObject* object,uint32_t symbolId, ValueSpan args, Value& ret);

};

// ============================================================================
    inline const ValueObjectProperty* FindUserObjectProperty(int typeID, uint32_t symbolId) {
        if (auto it = gUserObjectTypes.find(typeID); it != gUserObjectTypes.end()) {
            return it->second.findBySymbol(symbolId);
        }
        return nullptr;
    }




} //namespace
