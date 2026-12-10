//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#pragma once

#include <tuple>
#include <utility>
#include <type_traits>
#include <string_view>

#include "BaseTypeTraits.h"
#include "ValueTypeTraits.h"
#include "FunctionTraits.h"
#include "toolbox/ElfStorage.h"


namespace DreiZehn {
    // -------------------------------------------------------------------------
    // extractArg
    // -------------------------------------------------------------------------
    template<size_t I, size_t MinArgs, typename TargetType, typename DefaultsTuple>
    bool extractArg(ValueSpan args, const DefaultsTuple& defaults, TargetType& outVal) {
        if (I < args.size()) {
            if (!ValueConverter<TargetType>::check(args[I])) {
                return false;
            }
            outVal = ValueConverter<TargetType>::fromValue(args[I]);
            return true;
        } else {
            if constexpr (I >= MinArgs) {
                outVal = static_cast<TargetType>(std::get<I - MinArgs>(defaults));
                return true;
            }
            return false;
        }
    }

    // -------------------------------------------------------------------------
    // invokeTrampoline
    // -------------------------------------------------------------------------

    template<typename Func, typename... Defaults, size_t... Is>
    bool invokeTrampoline(
        Func func,
        ValueSpan args,
        Value& ret,
        const std::tuple<Defaults...>& defaults,
        std::index_sequence<Is...>
    ) {
        using Traits = FunctionTraits<Func>;
        using Ret = typename Traits::ReturnType;
        using ArgsTuple = typename Traits::ArgsTuple;

        constexpr size_t totalArgs = std::tuple_size_v<ArgsTuple>;
        constexpr size_t numDefaults = sizeof...(Defaults);
        static_assert(numDefaults <= totalArgs, "too many default arguments");
        constexpr size_t minArgs = totalArgs - numDefaults;

        if (args.size() < minArgs || args.size() > totalArgs) {
            return false;
        }

        ArgsTuple unpackedArgs;
        bool ok = (extractArg<Is, minArgs>(args, defaults, std::get<Is>(unpackedArgs)) && ...);
        if (!ok) {
            return false;
        }

        if constexpr (Traits::isMember) {
            if (std::get<0>(unpackedArgs) == nullptr) {
                Tools::errorf("Error: Attempted to call method on null object!\n");
                return false;
            }
        }

        auto call = [&](auto&&... unpacked) -> decltype(auto) {
            return std::invoke(func, std::forward<decltype(unpacked)>(unpacked)...);
        };

        if constexpr (std::is_void_v<Ret>) {
            std::apply(call, unpackedArgs);
            ret = Value();
        } else {
            Ret result = std::apply(call, unpackedArgs);
            ret = ValueConverter<std::decay_t<Ret>>::toValue(result);
        }
        return true;
    }
    // -------------------------------------------------------------------------
    // RegisterAutoFunction
    // -------------------------------------------------------------------------
    // // using CallBack = std::function<bool(ValueSpan, Value&)>;
    // // using FuncLookupMap = std::unordered_map<uint32_t, CallBack>;
    // // inline FuncLookupMap RegisteredFunctions;

    template<typename Func, typename... Defaults>
    void RegisterAutoFunction(
        std::string_view name,
        Func func,
        std::tuple<Defaults...> defaults = {},
        std::string_view usage = ""
    ) {

        std::string nameStr(name);
        std::string usageStr(usage);
        FunctionMap::RegisterFunction(nameStr, [func, defaults, nameStr, usage](ValueSpan args, Value& ret) -> bool {
            constexpr size_t totalArgs = std::tuple_size_v<typename FunctionTraits<Func>::ArgsTuple>;
            if (!invokeTrampoline(func, args, ret, defaults, std::make_index_sequence<totalArgs>{})) {
                if (!usage.empty()) {
                    Tools::errorf("usage: %s\n", usage.data());
                } else {
                    Tools::errorf("Invalid arguments for function '%s'\n", nameStr.data());
                }
                return false;
            }
            return true;
        } , usageStr );

        // uint32_t symbolId = SymbolTable::insert(nameStr);
        //
        // if (!usage.empty()) {
        //      uint32_t strId = StringTable::insert(usage.data());
        //      FunctionMap::RegisteredFunctionsDesc[symbolId] = strId;
        // }
        //
        // FunctionMap::RegisteredFunctions[symbolId] = [func, defaults, nameStr, usage](ValueSpan args, Value& ret) -> bool {
        //     constexpr size_t totalArgs = std::tuple_size_v<typename FunctionTraits<Func>::ArgsTuple>;
        //     if (!invokeTrampoline(func, args, ret, defaults, std::make_index_sequence<totalArgs>{})) {
        //         if (!usage.empty()) {
        //             Tools::errorf("usage: %s\n", usage.data());
        //         } else {
        //             Tools::errorf("Invalid arguments for function '%s'\n", nameStr.data());
        //         }
        //         return false;
        //     }
        //     return true;
        // };
    }

    //------------------------------------------------------------------------------
    // Object Methods:
    //------------------------------------------------------------------------------
    // NOTE: using NativeMethod = std::function<bool(ValueObject* self, ValueSpan args, Value& ret)>;

    template<typename Class, typename Ret, typename... Args, typename... Defaults, size_t... Is>
    bool invokeMethodTrampoline(
        Ret(Class::*method)(Args...),
                                ValueObject* self,
                                ValueSpan args,
                                Value& ret,
                                const std::tuple<Defaults...>& defaults,
                                std::index_sequence<Is...>
    ) {
        constexpr size_t totalArgs = sizeof...(Args);
        constexpr size_t numDefaults = sizeof...(Defaults);
        static_assert(numDefaults <= totalArgs, "too many default arguments");
        constexpr size_t minArgs = totalArgs - numDefaults;

        if (!self || !self->isA(UserObjectTraits<Class>::getTypeID()))  return false;

        if (args.size() < minArgs || args.size() > totalArgs) {
            return false;
        }

        std::tuple<std::decay_t<Args>...> unpackedArgs;
        bool ok = (extractArg<Is, minArgs>(args, defaults, std::get<Is>(unpackedArgs)) && ...);
        if (!ok) {
            return false;
        }

        Class* typedSelf = static_cast<Class*>(self);
        auto call = [&](auto&&... unpacked) -> decltype(auto) {
            return (typedSelf->*method)(std::forward<decltype(unpacked)>(unpacked)...);
        };

        if constexpr (std::is_void_v<Ret>) {
            std::apply(call, unpackedArgs);
            ret = Value();
        } else {
            Ret result = std::apply(call, unpackedArgs);
            ret = ValueConverter<std::decay_t<Ret>>::toValue(result);
        }
        return true;
    }


    template<typename Class, typename Ret, typename... Args, typename... Defaults>
    void RegisterAutoMethod(
        int typeID,
        std::string_view methodName,
        Ret(Class::*method)(Args...),
                            std::tuple<Defaults...> defaults = {},
                            std::string_view help = ""
    ) {
        constexpr uint32_t maxParams = sizeof...(Args);
        constexpr uint32_t numDefaults = sizeof...(Defaults);
        static_assert(numDefaults <= maxParams, "too many default arguments");
        constexpr uint32_t minParams = maxParams - numDefaults;

        MethodCallBack callback = [method, defaults, methodName, help](ValueObject* self, ValueSpan args, Value& ret) -> bool {
            if (!invokeMethodTrampoline(method, self, args, ret, defaults, std::index_sequence_for<Args...>{})) {
                Tools::errorf("Error calling %.*s: %.*s\n",
                              (int)methodName.size(), methodName.data(),
                              (int)help.size(), help.data());
                return false;
            }
            return true;
        };

        ValueObjectProperty prop;
        prop.mIsMethod  = true;
        std::string nameStr(methodName);
        prop.mSymbolId = SymbolTable::insert(nameStr);
        prop.mName      = std::move(nameStr);
        prop.mHelp      = std::string(help);
        prop.mMinParams = minParams;
        prop.mMaxParams = maxParams;
        prop.mCallback  = std::move(callback);

        prop.RegisterAtType(typeID);
    }

    template<typename Class, typename Ret, typename... Args, typename... Defaults>
    void RegisterAutoMethod(
        int typeID,
        std::string_view methodName,
        Ret(Class::*method)(Args...) const,
                            std::tuple<Defaults...> defaults = {},
                            std::string_view help = ""
    ) {
        auto nonConstMethod = reinterpret_cast<Ret(Class::*)(Args...)>(method);
        RegisterAutoMethod(typeID, methodName, nonConstMethod, std::move(defaults), help);
    }
    //------------------------------------------------------------------------------
    // Object Method but from Macro:
    //------------------------------------------------------------------------------
    template<typename Class, typename Ret, typename... Args, typename... Defaults>
    void RegisterAutoMethodFromStatic(
        int typeID,
        std::string_view methodName,
        Ret(*func)(Class*, Args...), // <-- Nimmt 'Class* self' als 1. Parameter entgegen!
                                      std::tuple<Defaults...> defaults = {},
                                      std::string_view help = ""
    ) {
        // 'self' wird NICHT mitgezählt, da es im Skript links vom Punkt steht (obj.method(args...))
        constexpr uint32_t maxParams = sizeof...(Args);
        constexpr uint32_t numDefaults = sizeof...(Defaults);
        static_assert(numDefaults <= maxParams, "too many default arguments");
        constexpr uint32_t minParams = maxParams - numDefaults;

        std::string nameStr(methodName);

        ValueObjectProperty prop;
        prop.mSymbolId  = SymbolTable::insert(nameStr);
        prop.mIsMethod  = true;
        prop.mName      = std::move(nameStr);
        prop.mHelp      = std::string(help);
        prop.mMinParams = minParams;
        prop.mMaxParams = maxParams;
        prop.mCallback  = [func, defaults, help](ValueObject* rawSelf, ValueSpan args, Value& ret) -> bool {
            if (!rawSelf || !rawSelf->isA(UserObjectTraits<Class>::getTypeID())) return false;
            if (args.size() < minParams || args.size() > maxParams) return false;

            std::tuple<std::decay_t<Args>...> unpackedArgs;
            auto unpack = [&]<size_t... Is>(std::index_sequence<Is...>) {
                return (extractArg<Is, minParams>(args, defaults, std::get<Is>(unpackedArgs)) && ...);
            };
            if (!unpack(std::index_sequence_for<Args...>{})) return false;

            Class* typedSelf = static_cast<Class*>(rawSelf);
            auto call = [&](auto&&... unpacked) -> decltype(auto) {
                return func(typedSelf, std::forward<decltype(unpacked)>(unpacked)...);
            };

            if constexpr (std::is_void_v<Ret>) {
                std::apply(call, unpackedArgs);
                ret = NaNValue;
            } else {
                Ret result = std::apply(call, unpackedArgs);
                ret = ValueConverter<std::decay_t<Ret>>::toValue(result);
            }
            return true;
        };

        prop.RegisterAtType(typeID);
    }

    //------------------------------------------------------------------------------
    // Object Method Assign:
    //------------------------------------------------------------------------------
    using AssignCallBack = std::function<Value*(ValueObject* self, ValueSpan args)>;

    template<typename Class, typename... Args, typename... Defaults, size_t... Is>
    Value* invokeAssignTrampoline(
        Value*(Class::*method)(Args...),
                                  ValueObject* self,
                                  ValueSpan args,
                                  const std::tuple<Defaults...>& defaults,
                                  std::index_sequence<Is...>
    ) {
        constexpr size_t totalArgs = sizeof...(Args);
        constexpr size_t numDefaults = sizeof...(Defaults);
        static_assert(numDefaults <= totalArgs, "too many default arguments!");
        constexpr size_t minArgs = totalArgs - numDefaults;

        if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return nullptr;
        if (args.size() < minArgs || args.size() > totalArgs) {
            return nullptr;
        }

        std::tuple<std::decay_t<Args>...> unpackedArgs;
        bool ok = (extractArg<Is, minArgs>(args, defaults, std::get<Is>(unpackedArgs)) && ...);
        if (!ok) {
            return nullptr;
        }

        Class* typedSelf = static_cast<Class*>(self);
        auto call = [&](auto&&... unpacked) -> Value* {
            return (typedSelf->*method)(std::forward<decltype(unpacked)>(unpacked)...);
        };

        return std::apply(call, unpackedArgs);
    }
    template<typename Class, typename... Args, typename... Defaults>
    void RegisterAutoAssignMethod(
        int typeID,
        std::string_view methodName,
        Value*(Class::*method)(Args...),
                                  std::tuple<Defaults...> defaults = {},
                                  std::string_view help = ""
    ) {
        constexpr uint32_t maxParams = sizeof...(Args);
        constexpr uint32_t minParams = maxParams - sizeof...(Defaults);

        AssignCallBack assignCb = [method, defaults, methodName, help](ValueObject* self, ValueSpan args) -> Value* {
            Value* ptr = invokeAssignTrampoline(method, self, args, defaults, std::index_sequence_for<Args...>{});
            if (!ptr) {
                Tools::errorf("Assign-Error calling %.*s: %.*s\n",
                              (int)methodName.size(), methodName.data(),
                              (int)help.size(), help.data());
            }
            return ptr;
        };

        MethodCallBack readCb = [assignCb](ValueObject* self, ValueSpan args, Value& ret) -> bool {
            Value* ptr = assignCb(self, args);
            if (!ptr) return false;
            ret = *ptr;
            return true;
        };

        ValueObjectProperty prop;
        std::string nameStr(methodName);
        prop.mSymbolId = SymbolTable::insert(nameStr);
        prop.mIsMethod       = true;
        prop.mName           = std::move(nameStr);
        prop.mHelp           = std::string(help);
        prop.mMinParams      = minParams;
        prop.mMaxParams      = maxParams;
        prop.mCallback       = std::move(readCb);
        prop.mAssignCallback = std::move(assignCb);

        prop.RegisterAtType(typeID);
    }

    // Example:
    // Value* VectorObject::onMethodCallGetAssignPtr(uint32_t methodNameSymbolId, ValueSpan args) {
    //     if (auto* prop = FindObjectPropertyBySymbol(TypeVectorObject, methodNameSymbolId)) {
    //         if (prop->mAssignCallback) {
    //             return prop->mAssignCallback(this, args);
    //         }
    //     }
    //     return ValueObject::onMethodCallGetAssignPtr(methodNameSymbolId, args);
    // }
    // RegisterAutoAssignMethod(TypeVectorObject, "at", &VectorObject::at, {}, "Access element at index");


    //------------------------------------------------------------------------------
    // Object Fields:
    //------------------------------------------------------------------------------
    template<typename Class, typename FieldType>
    void RegisterAutoField(
        int typeID,
        std::string_view fieldName,
        FieldType Class::*member,
        bool readOnly = false,
        std::string_view help = ""
    ) {
        using CleanType = std::decay_t<FieldType>;

        #ifndef DREIZEHN_NATIV_FIELD_TYPES
        static_assert(std::is_same_v<CleanType, Value>,
                      "Nativ field types are not supported! "
                      "You may set DREIZEHN_NATIV_FIELD_TYPES but this only works "
                      "experimental with AST Interpreter not with Bytecode "
                      "Use Value Type for fields!"
        );
        #endif


        std::string nameStr(fieldName);

        ValueObjectProperty prop;
        prop.mSymbolId   = SymbolTable::insert(nameStr);
        prop.mIsMethod   = false;
        prop.mIsReadOnly = readOnly;
        prop.mName       = std::move(nameStr);
        prop.mHelp       = std::string(help);

        if constexpr (std::is_same_v<CleanType, Value>) {
            prop.mGetFieldCallback = [member](ValueObject* self, Value& ret) -> bool {
                if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
                ret = static_cast<Class*>(self)->*member;
                return true;
            };

            if (!readOnly) {
                prop.mSetFieldCallback = [member](ValueObject* self, const Value& val) -> bool {
                    if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
                    static_cast<Class*>(self)->*member = val;
                    return true;
                };

                prop.mGetFieldPtrCallback = [member](ValueObject* self) -> Value* {
                    if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return nullptr;
                    return &(static_cast<Class*>(self)->*member);
                };
            } else {
                prop.mGetFieldPtrCallback = [](ValueObject*) -> Value* { return nullptr; };
            }
        } else {
            prop.mGetFieldCallback = [member](ValueObject* self, Value& ret) -> bool {
                if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
                ret = ValueConverter<CleanType>::toValue(static_cast<Class*>(self)->*member);
                return true;
            };

            if (!readOnly) {
                prop.mSetFieldCallback = [member](ValueObject* self, const Value& val) -> bool {
                    if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
                    if (!ValueConverter<CleanType>::check(val)) return false;
                    static_cast<Class*>(self)->*member = ValueConverter<CleanType>::fromValue(val);
                    return true;
                };
            }

            // NOTE Fallback not a Value!
            // TODO SIGNAL : FIELD_USE_GET_SET TODO!

            // if (!readOnly) {
            //     prop.mGetFieldPtrCallback = [](ValueObject*) -> Value* {
            //         return FIELD_USE_GET_SET; // TODO OR REMOVE!
            //     };
            // } else {
            //     prop.mGetFieldPtrCallback = [](ValueObject*) -> Value* {
            //         return nullptr; // Read-Only -> Fehler in der VM
            //     };
            // }

            prop.mGetFieldPtrCallback = [](ValueObject*) -> Value* {
                return nullptr;
            };
        }

        prop.RegisterAtType(typeID);
    }


    template<typename Class, typename Ret, typename SetterRet, typename SetterArg>
    void RegisterAutoProperty(
        int typeID,
        std::string_view propName,
        Ret(Class::*getter)() const,
        SetterRet(Class::*setter)(SetterArg),
        std::string_view help = ""
    ) {
        static_assert(std::is_void_v<SetterRet> || std::is_same_v<SetterRet, bool>,
                      "only void or bool as setter return type allowed");

        #ifndef DREIZEHN_NATIV_FIELD_TYPES
        static_assert(sizeof(Class) == 0,
                      "RegisterAutoProperty require DREIZEHN_NATIV_FIELD_TYPES! but is not recommented.");
        #endif

        std::string nameStr(propName);

        ValueObjectProperty prop;
        prop.mSymbolId   = SymbolTable::insert(nameStr);
        prop.mIsMethod   = false;
        prop.mIsReadOnly = (setter == nullptr);
        prop.mName       = std::move(nameStr);
        prop.mHelp       = std::string(help);

        // -- Getter --
        prop.mGetFieldCallback = [getter](ValueObject* self, Value& ret) -> bool {
            if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
            Class* typedSelf = static_cast<Class*>(self);
            ret = ValueConverter<std::decay_t<Ret>>::toValue((typedSelf->*getter)());
            return true;
        };

        // -- Setter --
        if (setter != nullptr) {
            prop.mSetFieldCallback = [setter](ValueObject* self, const Value& val) -> bool {
                if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
                using CleanArg = std::decay_t<SetterArg>;
                if (!ValueConverter<CleanArg>::check(val)) return false;

                Class* typedSelf = static_cast<Class*>(self);
                if constexpr (std::is_same_v<SetterRet, bool>) {
                    return (typedSelf->*setter)(ValueConverter<CleanArg>::fromValue(val));
                } else {
                    (typedSelf->*setter)(ValueConverter<CleanArg>::fromValue(val));
                    return true;
                }
            };

            // TODO other than Value linked !!!!
            prop.mGetFieldPtrCallback = [](ValueObject*) -> Value* {
                // return FIELD_USE_GET_SET;
                return nullptr;
            };
        } else {
            prop.mGetFieldPtrCallback = [](ValueObject*) -> Value* {
                return nullptr;
            };
        }

        prop.RegisterAtType(typeID);
    }

    // READ ONLY OVERLOAD
    template<typename Class, typename Ret>
    void RegisterAutoProperty(
        int typeID,
        std::string_view propName,
        Ret(Class::*getter)() const,
        std::string_view help = ""
    ) {
        void(Class::*nullSetter)(int) = nullptr;
        RegisterAutoProperty(typeID, propName, getter, nullSetter, help);
    }


    // OVERLOAD non-const Getter + Setter
    template<typename Class, typename Ret, typename SetterRet, typename SetterArg>
    void RegisterAutoProperty(
        int typeID,
        std::string_view propName,
        Ret(Class::*getter)(),
        SetterRet(Class::*setter)(SetterArg),
        std::string_view help = ""
    ) {
        auto constGetter = reinterpret_cast<Ret(Class::*)() const>(getter);
        RegisterAutoProperty(typeID, propName, constGetter, setter, help);
    }

    // OVERLOAD NON CONST READ ONLY GETTER
    template<typename Class, typename Ret>
    void RegisterAutoProperty(
        int typeID,
        std::string_view propName,
        Ret(Class::*getter)(),
        std::string_view help = ""
    ) {
        auto constGetter = reinterpret_cast<Ret(Class::*)() const>(getter);
        RegisterAutoProperty(typeID, propName, constGetter, help);
    }


    // NOTE: Example
    // bool Sprite::onGetField(uint32_t fieldSymbolId, Value& ret) {
    //     if (const auto* prop = FindUserObjectProperty(TypeSprite, fieldSymbolId)) {
    //         if (!prop->mIsMethod && prop->mGetFieldCallback) {
    //             return prop->mGetFieldCallback(this, ret);
    //         }
    //     }
    //     return Widget::onGetField(fieldSymbolId, ret);
    // }
    // -----
    //    RegisterAutoField(TypeSprite, "counter", &Sprite::mCounter, false, "Mutable counter");
    // -----

    //------------------------------------------------------------------------------
    // Native Structs:
    //------------------------------------------------------------------------------




}// namespace DreiZehn

//------------------------------------------------------------------------------
// Class Macro
//------------------------------------------------------------------------------

#define IMPLEMENT_CLASS(type,id) \
template<> \
struct DreiZehn::UserObjectTraits<type> { \
    static int getTypeID() { return id; } \
};


#define IMPLEMENT_STRUCT(type, id) \
template<> \
struct DreiZehn::NativeStructTraits<type> { \
    static constexpr uint16_t getTypeID() { return id; } \
    static DreiZehn::ElfStorage<type>& getStorage() { \
        static DreiZehn::ElfStorage<type> storage; \
        static bool registered = (DreiZehn::NativeStructRegistry::registerStorage(id, &storage), true); \
        (void)registered; \
        return storage; \
    } \
};


//------------------------------------------------------------------------------
// Functions
//------------------------------------------------------------------------------
// NOTE: Example without Macro:
// RegisterAutoFunction("SDL_RenderClear", &SDL_RenderClear);

// ElfScript / T3D like macro:
#define DEFINE_FUNCTION(name, retType, args, defaults, usage) \
static retType _impl_##name args; \
struct _reg_##name { \
    _reg_##name() { \
        RegisterAutoFunction(#name, &_impl_##name, std::make_tuple defaults, #name #args " - " usage); \
    } \
}; \
static _reg_##name _inst_##name; \
static retType _impl_##name args

// For foo::bar function style
#define DEFINE_NS_FUNCTION(ns, name, retType, args, defaults, usage) \
static retType _impl_##ns##_##name args; \
struct _reg_##ns##_##name { \
    _reg_##ns##_##name() { \
        RegisterAutoFunction(#ns "::" #name, &_impl_##ns##_##name, std::make_tuple defaults, #ns "::" #name #args " - " usage); \
    } \
}; \
static _reg_##ns##_##name _inst_##ns##_##name; \
static retType _impl_##ns##_##name args

//------------------------------------------------------------------------------
// Methods:
//------------------------------------------------------------------------------


// NOTE: Example
// REGISTER_ENGINE_METHOD(Sprite, setPosition, (0.0f), "Sprite_setPosition(sprite, x, y, [z=0])");
// REGISTER_ENGINE_METHOD(Sprite, getX, (), "Sprite_getX(sprite)");


#define REGISTER_METHOD(className, methodName, defaults, usage) \
RegisterAutoFunction(#className "_" #methodName, &className::methodName, std::make_tuple defaults, usage)

#define DEFINE_METHOD(className, methodName, retType, args, defaults, usage) \
static retType _method_##className##_##methodName args; \
struct _reg_##className##_##methodName { \
    _reg_##className##_##methodName() { \
        RegisterAutoMethodFromStatic( \
        UserObjectTraits<className>::getTypeID(), \
        #methodName, \
        &_method_##className##_##methodName, \
        std::make_tuple defaults, \
        usage \
        ); \
    } \
}; \
static _reg_##className##_##methodName _inst_##className##_##methodName; \
static retType _method_##className##_##methodName args






