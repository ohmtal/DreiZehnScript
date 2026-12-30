//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#pragma once

#include <string>
#include <algorithm>
#include <iostream>
#include <variant>
#include <span>
#include <memory>
#include <functional>
#include "toolbox/Tools.h"
#include "toolbox/SymbolTable.h"
#include "core/Types.h"

#include "templates/BaseTypeTraits.h"

namespace DreiZehn{
class Value;
namespace FunctionMap{ struct  ScriptFunction;  using CallBack = std::function< bool ( ValueSpan, Value& )>; }


// =============================================================================
// --- RegisterUserObjectType ---
// =============================================================================
struct ValueObject;
class Environment;
int RegisterUserObjectType(std::string typeName);
const char* GetObjectTypeName(ValueObject* object);
const char* GetObjectTypeNameByTypeId(int typeId);


// =============================================================================
// --- Callbacks ---
// =============================================================================
using MethodCallBack = std::function< bool ( ValueObject* object,ValueSpan, Value& )>;
using AssignCallBack = std::function<Value*(ValueObject* self, ValueSpan args)>;

using FieldGetCallBack = std::function<bool(ValueObject* self, Value& ret)>;
using FieldSetCallBack = std::function<bool(ValueObject* self, const Value& val)>;
using FieldPtrCallBack = std::function<Value*(ValueObject* self)>;
// =============================================================================
// --- ValueObjectProperty, UserObjectDefintion  ---
// =============================================================================
struct MethodProperties {
    uint32_t mMinParams = 0;
    uint32_t mMaxParams = 0;
    MethodCallBack mCallback = nullptr;
    AssignCallBack mAssignCallback = nullptr;
};

struct FieldProperties {
    // new field properties:
    bool mIsReadOnly = false;
    FieldGetCallBack mGetFieldCallback = nullptr;
    FieldSetCallBack mSetFieldCallback = nullptr;
    FieldPtrCallBack mGetFieldPtrCallback = nullptr;
};


struct ValueObjectProperty {
    uint32_t mSymbolId = 0;
    uint32_t mHelpId = 0;

    std::variant<MethodProperties, FieldProperties> props;

    /// Static
    ValueObjectProperty(){}

    // Method
    ValueObjectProperty(std::string name,  uint32_t minParams, uint32_t maxParams
    , std::string help, int valueObjectTypeId, MethodCallBack cb = 0 )
    {
        mSymbolId = SymbolTable::insert(name);
        mHelpId = StringTable::insert(help);
        if (valueObjectTypeId > 0) RegisterAtType(valueObjectTypeId);
        props = MethodProperties {
            .mMinParams = minParams,
            .mMaxParams = maxParams,
            .mCallback = cb,
        };
    }

    // Field
    ValueObjectProperty(std::string name,  std::string help , int valueObjectTypeId )
    {
        mSymbolId = SymbolTable::insert(name);
        mHelpId = StringTable::insert(help);
        if (valueObjectTypeId > 0) RegisterAtType(valueObjectTypeId);
        props = FieldProperties{};
    }

    inline bool isMethod() const {
        return std::holds_alternative<MethodProperties>(props);
    }
    void RegisterAtType(int valueObjectTypeId);
    const std::string& getName() const;
    const std::string& getHelp() const;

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

    const MethodProperties* asMethod() const noexcept {
        return std::get_if<MethodProperties>(&props);
    }

    const FieldProperties* asField() const noexcept {
        return std::get_if<FieldProperties>(&props);
    }

    // return values:
    // -0 symbolId does not match
    // -1 args size does not match
    // -2 no callback set
    // -3 callback returned false
    //  1 success
    int callMethod(ValueObject* object,uint32_t symbolId, ValueSpan args, Value& ret);

};


// =============================================================================
// --- UserObjectDefintion ---
// =============================================================================
//NOTE: use:
//          const ValueObjectProperty* FindUserObjectProperty(int typeID, uint32_t symbolId)
// for fast query!
struct UserObjectDefintion {
    std::string mName; //FIXME FAT STRING!
    std::vector<ValueObjectProperty> mProperties;

    void addProperty(const ValueObjectProperty& prop);
    void addProperty(ValueObjectProperty&& prop);
    const ValueObjectProperty* findBySymbol(uint32_t symbolId) const;
    // dummfug const uint32_t fetchBySymbol(uint32_t symbolId, ValueObjectProperty* property);
private:
    void sortProperties();
};

// inline int gLastValueObjectType = 0;
inline std::vector<UserObjectDefintion> gUserObjectDefintions;

// ------ Cache -----

struct MethodCache {
    U32 objectType = 0;
    U32 classSymbolId = 0;
    U32 methodNameSymbolId = 0;
    FunctionMap::ScriptFunction* sf = nullptr;
    const ValueObjectProperty* vop = nullptr;
};


enum class FieldCacheKind : uint8_t {
    Empty = 0,
    NativeProperty,
    DynamicInstance
};

struct ObjectFieldCache {
    uint32_t symId      = 0;
    FieldCacheKind kind = FieldCacheKind::Empty;

    union {
        struct {
            uint32_t objectType;
            const ValueObjectProperty* vop;
        } native;

        struct {
            const ValueObject* obj;
            Value* fieldPtr;
        } dynamic;
    } data{};
};

// // enum class ObjectPropertyType {
// //     Static,
// //     Dynymic,
// //     Method,
// //     ScriptMethod,
// //     NONE
// // };
// // struct ObjectProperyCache {
// //     union  {
// //         ValueObjectProperty* propertyPointer;   // Static .. too fat?!
// //         FunctionMap::ScriptFunction* sfPtr;     // ScriptMethod
// //         FunctionMap::CallBack* cbPtr;           // Method pointer
// //     } ptr;
// //     ObjectPropertyType mType = ObjectPropertyType::NONE;
// // };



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
    bool mDisableDynamicFieldReadWrite = false; // deny field read write - used in ArrayObject



    // cache the type name for user methods
    std::string mObjectTypeName = "";

    std::unordered_map<uint32_t, FunctionMap::ScriptFunction* > mMethodMap;

    std::vector<std::unique_ptr<Value>> mDynamicFieldValues;
    std::unordered_map<uint32_t, size_t > mDynmaicFieldIndex;
    bool mValidateFieldName = true;

    FunctionMap::ScriptFunction* getScriptMethod(uint32_t methodId) ;

    // virtual ~ValueObject() = default;
    virtual ~ValueObject();

    Value* insertUpdateDynamicField(uint32_t fieldSymbolId, const Value& value);
    Value* getDynamicFieldPtr(uint32_t fieldSymbolId);
    size_t getDynamicFieldCount();
    Value* getDynamicFieldPtrByIndex(size_t index);
    bool   SymbolIdByIndex(size_t index, uint32_t& symbolId);

    // 1.0 not longer virtual
    bool onGetField(uint32_t fieldSymbolId, Value& ret);
    bool onSetField(uint32_t fieldSymbolId, const Value& value);

    // Cached versions:
    bool onGetField(uint32_t fieldSymbolId, Value& ret, ObjectFieldCache& cache);
    Value* onGetFieldPtr(uint32_t fieldSymbolId, ObjectFieldCache& cache);
    bool onSetField(uint32_t fieldSymbolId, const Value& value, ObjectFieldCache& cache);


    // 1.0 need some more field infos for caching here :
    //  - is it static or dynamic
    //  - fieldIndex



    // this does not check for insert allowed!
    bool addDynamicField(const std::string & fieldName, const Value& value);

    bool onMethodCall(Environment& env, uint32_t methodNameSymbolId,  ValueSpan args, Value& ret,  MethodCache& cache );
    bool onMethodCall(Environment& env, uint32_t methodNameSymbolId,  ValueSpan args, Value& ret );

    Value* onMethodCallGetAssignPtr(Environment& env, uint32_t methodNameSymbolId,  ValueSpan args);

    const ValueObjectProperty* loopupValueObjectProperty(uint32_t symId);
    const ValueObjectProperty* loopupValueObjectProperty(Environment& env, uint32_t symId);
    const AssignCallBack lookupMethodAssignCallBack(Environment& env, uint32_t symId);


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

    ValueObject* setClassName(const std::string& name);
    const std::string& getClassName() const;
    const U32 getClassSymId() const;
    const bool isScriptMethod(const std::string& methodName) ;
private:
    std::string mClassName = "";
    U32 mClassNameSymbolId = 0;

    bool isField(const std::string& name);
    Value setField(const std::string& name,const Value& value);
     Value* getField(const Value& searchVal);
    const std::string& getFieldName(U32 index);
    U32 getFieldCount();

protected:
    ValueObject(int t);
    Environment* mEnvPtr = nullptr;
};


// Trampolin
template<>
struct UserObjectTraits<ValueObject> {
    static int getTypeID() { return TypeValueObject; }
};


// =============================================================================
// --- ValueObjectProperty, UserObjectDefintion  ---
// =============================================================================
inline const ValueObjectProperty* FindUserObjectProperty(int typeID, uint32_t symbolId) {
    assert(typeID < gUserObjectDefintions.size() && "FindUserObjectProperty typeId out of bounds!");
    return gUserObjectDefintions[typeID].findBySymbol(symbolId);
}



} //namespace
