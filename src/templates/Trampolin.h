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



namespace DreiZehn {



    // -------------------------------------------------------------------------
    // extractArg
    // -------------------------------------------------------------------------
    template<size_t I, size_t DefaultOffset, typename DefaultsTuple, typename TargetType>
    bool extractArg(ValueSpan args, const DefaultsTuple& defaults, TargetType& outArg) {
        using Conv = ValueConverter<TargetType>;

        if constexpr (is_variadic_converter<Conv>::value) {
            ValueSpan remaining = (I <= args.size()) ? args.subspan(I) : ValueSpan{};
            if (!Conv::check(remaining)) {
                return false;
            }
            outArg = Conv::fromValue(remaining);
            return true;
        } else {
            if (I < args.size()) {
                if (!Conv::check(args[I])) {
                    return false;
                }
                outArg = Conv::fromValue(args[I]);
                return true;
            } else {
                constexpr size_t numDefaults = std::tuple_size_v<DefaultsTuple>;
                if constexpr (numDefaults > 0 && I >= DefaultOffset && (I - DefaultOffset) < numDefaults) {
                    outArg = std::get<I - DefaultOffset>(defaults);
                    return true;
                } else {
                    return false;
                }
            }
        }
    }
    // -------------------------------------------------------------------------
    // Functions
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
        using VInfo = TupleVariadicInfo<ArgsTuple>;

        constexpr size_t totalArgs   = std::tuple_size_v<ArgsTuple>;
        constexpr size_t baseArgs    = VInfo::has_variadic ? (totalArgs - 1) : totalArgs;
        constexpr size_t numDefaults = sizeof...(Defaults);

        static_assert(numDefaults <= baseArgs, "too many default arguments");
        static_assert(!VInfo::has_variadic || numDefaults == 0, "variadic functions cannot have default arguments");

        constexpr size_t minArgs = (baseArgs - numDefaults) + VInfo::min_extra;
        constexpr size_t maxArgs = baseArgs + VInfo::max_extra;

        if (args.size() < minArgs || args.size() > maxArgs) {
            return false;
        }

        ArgsTuple unpackedArgs;
        constexpr size_t defaultOffset = baseArgs - numDefaults;
        bool ok = (extractArg<Is, defaultOffset>(args, defaults, std::get<Is>(unpackedArgs)) && ...);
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
            using RetConv = ValueConverter<std::decay_t<Ret>>;

            if constexpr (requires { RetConv::isValidReturn(result); }) {
                if (!RetConv::isValidReturn(result)) {
                    return false;
                }
            }

            ret = RetConv::toValue(result);
        }
        return true;


        // // // if constexpr (std::is_void_v<Ret>) {
        // // //     std::apply(call, unpackedArgs);
        // // //     ret = Value();
        // // // } else {
        // // //     Ret result = std::apply(call, unpackedArgs);
        // // //     ret = ValueConverter<std::decay_t<Ret>>::toValue(result);
        // // // }
        // // // return true;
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
        std::string_view help = ""
    ) {
        using Traits = FunctionTraits<Func>;
        using Ret = typename Traits::ReturnType;
        using ArgsTuple = typename Traits::ArgsTuple;

        std::string nameStr(name);
        std::string sig = buildSignature<Ret, ArgsTuple>(name, defaults);

        std::string fullHelp = help.empty() ? sig : (sig + " - " + std::string(help));

        FunctionMap::RegisterFunction(nameStr, [func, defaults, nameStr, fullHelp](ValueSpan args, Value& ret) -> bool {
            constexpr size_t totalArgs = std::tuple_size_v<ArgsTuple>;
            if (!invokeTrampoline(func, args, ret, defaults, std::make_index_sequence<totalArgs>{})) {
                Tools::errorf("usage: %s\n ==>  Arguments:", fullHelp.c_str());
                for (auto arg: args) { Tools::printf(" [%s]",arg.toString().c_str());}
                Tools::printf("\n");
                // return false;
                return true; //only error no cancel
            }
            return true;
        }, fullHelp);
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
        using VInfo = VariadicInfo<Args...>;
        constexpr size_t baseArgs    = VInfo::has_variadic ? (sizeof...(Args) - 1) : sizeof...(Args);
        constexpr size_t numDefaults = sizeof...(Defaults);

        static_assert(numDefaults <= baseArgs, "too many default arguments");
        static_assert(!VInfo::has_variadic || numDefaults == 0, "variadic methods cannot have default arguments");

        constexpr size_t minArgs = (baseArgs - numDefaults) + VInfo::min_extra;
        constexpr size_t maxArgs = baseArgs + VInfo::max_extra;

        if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;

        if (args.size() < minArgs || args.size() > maxArgs) {
            return false;
        }

        std::tuple<std::decay_t<Args>...> unpackedArgs;
        constexpr size_t defaultOffset = baseArgs - numDefaults;
        bool ok = (extractArg<Is, defaultOffset>(args, defaults, std::get<Is>(unpackedArgs)) && ...);
        if (!ok) {
            return false;
        }

        Class* typedSelf = static_cast<Class*>(self);
        auto call = [&](auto&&... unpacked) -> decltype(auto) {
            return (typedSelf->*method)(std::forward<decltype(unpacked)>(unpacked)...);
        };

        // // // if constexpr (std::is_void_v<Ret>) {
        // // //     std::apply(call, unpackedArgs);
        // // //     ret = Value();
        // // // } else {
        // // //     Ret result = std::apply(call, unpackedArgs);
        // // //     ret = ValueConverter<std::decay_t<Ret>>::toValue(result);
        // // // }
        // // // return true;
        if constexpr (std::is_void_v<Ret>) {
            std::apply(call, unpackedArgs);
            ret = Value();
        } else {
            Ret result = std::apply(call, unpackedArgs);
            using RetConv = ValueConverter<std::decay_t<Ret>>;

            if constexpr (requires { RetConv::isValidReturn(result); }) {
                if (!RetConv::isValidReturn(result)) {
                    return false;
                }
            }

            ret = RetConv::toValue(result);
        }
        return true;

    }


    // -----

    template<typename Class, typename Ret, typename... Args, typename... Defaults>
    void RegisterAutoMethod(
        int typeID,
        std::string_view methodName,
        Ret(Class::*method)(Args...),
                            std::tuple<Defaults...> defaults = {},
                            std::string_view help = ""
    ) {
        using VInfo = VariadicInfo<Args...>;
        constexpr uint32_t baseParams = VInfo::has_variadic ? (sizeof...(Args) - 1) : sizeof...(Args);
        constexpr uint32_t numDefaults = sizeof...(Defaults);

        static_assert(numDefaults <= baseParams, "too many default arguments");
        static_assert(!VInfo::has_variadic || numDefaults == 0, "variadic methods cannot have default arguments");

        constexpr uint32_t minParams = (baseParams - numDefaults) + VInfo::min_extra;
        constexpr uint32_t maxParams = baseParams + VInfo::max_extra;

        std::string sig = buildSignature<Ret, std::tuple<Args...>>(methodName, defaults);

        // std::string sig = buildSignature<Ret, std::tuple<Args...>, sizeof...(Defaults)>(methodName, defaults);
        std::string fullHelp = help.empty() ? sig : (sig + " - " + std::string(help));
        std::string nameStr(methodName);

        MethodCallBack callback = [method, defaults, nameStr, fullHelp](ValueObject* self, ValueSpan args, Value& ret) -> bool {
            if (!invokeMethodTrampoline(method, self, args, ret, defaults, std::index_sequence_for<Args...>{})) {
                Tools::errorf("usage %s: %s\n ==> Arguments:", nameStr.c_str(), fullHelp.c_str());
                for (auto arg: args) { Tools::printf(" [%s]",arg.toString().c_str());}
                Tools::printf("\n");
                // return false;
                return true; // soft error
            }
            return true;
        };

        ValueObjectProperty prop;
        prop.mSymbolId  = SymbolTable::insert(nameStr);
        prop.mHelpId    = StringTable::insert(fullHelp);
        prop.props = MethodProperties {
            .mMinParams = minParams,
            .mMaxParams = maxParams,
            .mCallback  = std::move(callback)
        };

        prop.RegisterAtType(typeID);
    }

    //------------------------------------------------------------------------------
    // Object Method with sub object
    //------------------------------------------------------------------------------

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


    template<typename Class, typename SubClass, typename Ret, typename... Args, typename... Defaults>
    void RegisterAutoMethod(
        int typeID,
        std::string_view methodName,
        SubClass Class::*member,
        Ret(SubClass::*method)(Args...),
        std::tuple<Defaults...> defaults = {},
        std::string_view help = ""
    ) {
        using VInfo = VariadicInfo<Args...>;
        constexpr uint32_t baseParams = VInfo::has_variadic ? (sizeof...(Args) - 1) : sizeof...(Args);
        constexpr uint32_t numDefaults = sizeof...(Defaults);

        static_assert(numDefaults <= baseParams, "too many default arguments");
        static_assert(!VInfo::has_variadic || numDefaults == 0, "variadic methods cannot have default arguments");

        constexpr uint32_t minParams = (baseParams - numDefaults) + VInfo::min_extra;
        constexpr uint32_t maxParams = baseParams + VInfo::max_extra;

        std::string sig = buildSignature<Ret, std::tuple<Args...>>(methodName, defaults);
        std::string fullHelp = help.empty() ? sig : (sig + " - " + std::string(help));
        std::string nameStr(methodName);

        MethodCallBack callback = [member, method, defaults, nameStr, fullHelp](ValueObject* self, ValueSpan args, Value& ret) -> bool {
            if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) {
                Tools::errorf("Error calling %s: invalid object type\n", nameStr.c_str());
                return false;
            }

            SubClass& subObj = static_cast<Class*>(self)->*member;

            auto wrapper = [&subObj, method](Args... callArgs) -> Ret {
                return (subObj.*method)(std::forward<Args>(callArgs)...);
            };

            if (!invokeTrampoline(wrapper, args, ret, defaults, std::index_sequence_for<Args...>{})) {
                Tools::errorf("Error calling %s: %s\n", nameStr.c_str(), fullHelp.c_str());
                return false;
            }
            return true;
        };

        ValueObjectProperty prop;
        prop.mSymbolId  = SymbolTable::insert(nameStr);
        prop.mHelpId    = StringTable::insert(fullHelp);
        prop.props = MethodProperties {
            .mMinParams = minParams,
            .mMaxParams = maxParams,
            .mCallback  = std::move(callback)
        };

        prop.RegisterAtType(typeID);
    }

    template<typename Class, typename SubClass, typename Ret, typename... Args, typename... Defaults>
    void RegisterAutoMethod(
        int typeID,
        std::string_view methodName,
        SubClass Class::*member,
        Ret(SubClass::*method)(Args...) const,
        std::tuple<Defaults...> defaults = {},
        std::string_view help = ""
    ) {
        auto nonConstMethod = reinterpret_cast<Ret(SubClass::*)(Args...)>(method);
        RegisterAutoMethod(typeID, methodName, member, nonConstMethod, std::move(defaults), help);
    }


    //------------------------------------------------------------------------------
    // Object Method but from Macro:
    //------------------------------------------------------------------------------
    template<typename Class, typename Ret, typename... Args, typename... Defaults>
    void RegisterAutoMethodFromStatic(
        int typeID,
        std::string_view methodName,
        Ret(*func)(Class*, Args...), // <-- 'Class* self' first Parameter
        std::tuple<Defaults...> defaults = {},
        std::string_view help = ""
    ) {
        using VInfo = VariadicInfo<Args...>;
        constexpr uint32_t baseParams = VInfo::has_variadic ? (sizeof...(Args) - 1) : sizeof...(Args);
        constexpr uint32_t numDefaults = sizeof...(Defaults);

        static_assert(numDefaults <= baseParams, "too many default arguments");
        static_assert(!VInfo::has_variadic || numDefaults == 0, "variadic methods cannot have default arguments");

        constexpr uint32_t minParams = (baseParams - numDefaults) + VInfo::min_extra;
        constexpr uint32_t maxParams = baseParams + VInfo::max_extra;
        constexpr size_t defaultOffset = baseParams - numDefaults;

        // Signatur automatisch aus Ret und Args... (ohne Class*) generieren
        std::string sig = buildSignature<Ret, std::tuple<Args...>>(methodName, defaults);
        std::string fullHelp = help.empty() ? sig : (sig + " - " + std::string(help));
        std::string nameStr(methodName);

        ValueObjectProperty prop;
        prop.mSymbolId  = SymbolTable::insert(nameStr);
        prop.mHelpId    = StringTable::insert(fullHelp);
        prop.props = MethodProperties {
            .mMinParams = minParams,
            .mMaxParams = maxParams,
            . mCallback = [func, defaults, nameStr, fullHelp](ValueObject* rawSelf, ValueSpan args, Value& ret) -> bool {
                auto fail = [&]() -> bool {
                    Tools::errorf("Error calling %s: %s\n", nameStr.c_str(), fullHelp.c_str());
                    return false;
                };

                if (!rawSelf || !rawSelf->isA(UserObjectTraits<Class>::getTypeID())) return fail();
                if (args.size() < minParams || args.size() > maxParams) return fail();

                std::tuple<std::decay_t<Args>...> unpackedArgs;
                auto unpack = [&]<size_t... Is>(std::index_sequence<Is...>) {
                    return (extractArg<Is, defaultOffset>(args, defaults, std::get<Is>(unpackedArgs)) && ...);
                };
                if (!unpack(std::index_sequence_for<Args...>{})) return fail();

                Class* typedSelf = static_cast<Class*>(rawSelf);
                auto call = [&](auto&&... unpacked) -> decltype(auto) {
                    return func(typedSelf, std::forward<decltype(unpacked)>(unpacked)...);
                };

                if constexpr (std::is_void_v<Ret>) {
                    std::apply(call, unpackedArgs);
                    ret = Value();
                } else {
                    Ret result = std::apply(call, unpackedArgs);
                    using RetConv = ValueConverter<std::decay_t<Ret>>;

                    if constexpr (requires { RetConv::isValidReturn(result); }) {
                        if (!RetConv::isValidReturn(result)) {
                            return fail();
                        }
                    }

                    ret = RetConv::toValue(result);
                }
                return true;
            } // Lambda
        }; // MethodProperties
        prop.RegisterAtType(typeID);
    }



    //------------------------------------------------------------------------------
    // Object Method Assign: the method can be assigned
    // using AssignCallBack = std::function<Value*(ValueObject* self, ValueSpan args)>;
    //------------------------------------------------------------------------------
    template<typename Class, typename... Args, typename... Defaults, size_t... Is>
    Value* invokeAssignTrampoline(
        Value*(Class::*method)(Args...),
                                  ValueObject* self,
                                  ValueSpan args,
                                  const std::tuple<Defaults...>& defaults,
                                  std::index_sequence<Is...>
    ) {
        using VInfo = VariadicInfo<Args...>;
        constexpr size_t baseArgs    = VInfo::has_variadic ? (sizeof...(Args) - 1) : sizeof...(Args);
        constexpr size_t numDefaults = sizeof...(Defaults);

        static_assert(numDefaults <= baseArgs, "too many default arguments!");
        static_assert(!VInfo::has_variadic || numDefaults == 0, "variadic methods cannot have default arguments");

        constexpr size_t minArgs = (baseArgs - numDefaults) + VInfo::min_extra;
        constexpr size_t maxArgs = baseArgs + VInfo::max_extra;

        if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return nullptr;
        if (args.size() < minArgs || args.size() > maxArgs) {
            return nullptr;
        }

        std::tuple<std::decay_t<Args>...> unpackedArgs;
        constexpr size_t defaultOffset = baseArgs - numDefaults;
        bool ok = (extractArg<Is, defaultOffset>(args, defaults, std::get<Is>(unpackedArgs)) && ...);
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
        using VInfo = VariadicInfo<Args...>;
        constexpr uint32_t baseParams = VInfo::has_variadic ? (sizeof...(Args) - 1) : sizeof...(Args);
        constexpr uint32_t numDefaults = sizeof...(Defaults);

        static_assert(numDefaults <= baseParams, "too many default arguments");
        static_assert(!VInfo::has_variadic || numDefaults == 0, "variadic methods cannot have default arguments");

        constexpr uint32_t minParams = (baseParams - numDefaults) + VInfo::min_extra;
        constexpr uint32_t maxParams = baseParams + VInfo::max_extra;

        std::string sig = buildSignature<Value, std::tuple<Args...>>(methodName, defaults);
        std::string fullHelp = help.empty() ? sig : (sig + " - " + std::string(help));
        std::string nameStr(methodName);

        AssignCallBack assignCb = [method, defaults, nameStr, fullHelp](ValueObject* self, ValueSpan args) -> Value* {
            Value* ptr = invokeAssignTrampoline(method, self, args, defaults, std::index_sequence_for<Args...>{});
            if (!ptr) {
                Tools::errorf("Assign-Error calling %s: %s\n", nameStr.c_str(), fullHelp.c_str());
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
        prop.mSymbolId       = SymbolTable::insert(nameStr);
        prop.mHelpId    = StringTable::insert(fullHelp);
        prop.props = MethodProperties {
            .mMinParams = minParams,
            .mMaxParams = maxParams,
            .mCallback       = std::move(readCb),
            .mAssignCallback = std::move(assignCb)
        };

        prop.RegisterAtType(typeID);
    }



    // NOTE: Example:
    // Value* VectorObject::onMethodCallGetAssignPtr(uint32_t methodNameSymbolId, ValueSpan args) {
    //     if (auto* prop = FindObjectPropertyBySymbol(TypeVectorObject, methodNameSymbolId)) {
    //         if (prop->mAssignCallback) {
    //             return prop->mAssignCallback(this, args);
    //         }
    //     }
    //     return ValueObject::onMethodCallGetAssignPtr(methodNameSymbolId, args);
    // }
    // RegisterAutoAssignMethod(TypeVectorObject, "at", &VectorObject::at, {}, "Access element at index");
    // ------------------------------------------------------------------------------------------
    template<typename Class, typename... Args, typename... Defaults>
    void RegisterAutoAssignMethodFromStatic(
        int typeID,
        std::string_view methodName,
        Value*(*func)(Class*, Args...), // <-- 'Class* self' als erster Parameter, Rückgabe Value*
                                            std::tuple<Defaults...> defaults = {},
                                            std::string_view help = ""
    ) {
        using VInfo = VariadicInfo<Args...>;
        constexpr uint32_t baseParams = VInfo::has_variadic ? (sizeof...(Args) - 1) : sizeof...(Args);
        constexpr uint32_t numDefaults = sizeof...(Defaults);

        static_assert(numDefaults <= baseParams, "too many default arguments");
        static_assert(!VInfo::has_variadic || numDefaults == 0, "variadic methods cannot have default arguments");

        constexpr uint32_t minParams = (baseParams - numDefaults) + VInfo::min_extra;
        constexpr uint32_t maxParams = baseParams + VInfo::max_extra;
        constexpr size_t defaultOffset = baseParams - numDefaults;

        // Signatur mit "any" als zuweisbarem Rückgabetyp generieren
        std::string sig = buildSignature<Value, std::tuple<Args...>>(methodName, defaults);
        std::string fullHelp = help.empty() ? sig : (sig + " - " + std::string(help));
        std::string nameStr(methodName);

        AssignCallBack assignCb = [func, defaults, nameStr, fullHelp](ValueObject* rawSelf, ValueSpan args) -> Value* {
            auto fail = [&]() -> Value* {
                Tools::errorf("Assign-Error calling %s: %s\n", nameStr.c_str(), fullHelp.c_str());
                return nullptr;
            };

            if (!rawSelf || !rawSelf->isA(UserObjectTraits<Class>::getTypeID())) return fail();
            if (args.size() < minParams || args.size() > maxParams) return fail();

            std::tuple<std::decay_t<Args>...> unpackedArgs;
            auto unpack = [&]<size_t... Is>(std::index_sequence<Is...>) {
                return (extractArg<Is, defaultOffset>(args, defaults, std::get<Is>(unpackedArgs)) && ...);
            };
            if (!unpack(std::index_sequence_for<Args...>{})) return fail();

            Class* typedSelf = static_cast<Class*>(rawSelf);
            auto call = [&](auto&&... unpacked) -> Value* {
                return func(typedSelf, std::forward<decltype(unpacked)>(unpacked)...);
            };

            Value* ptr = std::apply(call, unpackedArgs);
            if (!ptr) return fail();
            return ptr;
        };

        MethodCallBack readCb = [assignCb](ValueObject* self, ValueSpan args, Value& ret) -> bool {
            Value* ptr = assignCb(self, args);
            if (!ptr) return false;
            ret = *ptr;
            return true;
        };

        ValueObjectProperty prop;
        prop.mSymbolId       = SymbolTable::insert(nameStr);
        prop.mHelpId    = StringTable::insert(fullHelp);
        prop.props = MethodProperties {
            .mMinParams = minParams,
            .mMaxParams = maxParams,
            .mCallback       = std::move(readCb),
            .mAssignCallback = std::move(assignCb)
        };

        prop.RegisterAtType(typeID);
    }

    //------------------------------------------------------------------------------
    // Object Fields:
    //------------------------------------------------------------------------------
    template<typename Obj, typename FirstMember, typename... RestMembers>
    decltype(auto) resolveMemberChain(Obj& obj, FirstMember first, RestMembers... rest) {
        if constexpr (sizeof...(RestMembers) == 0) {
            return (obj.*first);
        } else {
            return resolveMemberChain(obj.*first, rest...);
        }
    }

    template<typename Class, typename... Members>
    using ResolvedFieldType = std::decay_t<decltype(resolveMemberChain(std::declval<Class&>(), std::declval<Members>()...))>;

    template<typename Class, typename... Members>
    requires (sizeof...(Members) >= 1)
    void RegisterAutoFieldImpl(
        int typeID,
        std::string_view fieldName,
        bool readOnly,
        std::string_view help,
        Members... members
    ) {
        using CleanType = ResolvedFieldType<Class, Members...>;

        std::string nameStr(fieldName);
        std::string sig = buildFieldSignature<CleanType>(fieldName, readOnly);
        std::string fullHelp = help.empty() ? sig : (sig + " - " + std::string(help));

        ValueObjectProperty prop;
        prop.mSymbolId = SymbolTable::insert(nameStr);
        prop.mHelpId   = StringTable::insert(fullHelp);

        // using emplace !!
        auto& field = prop.props.emplace<FieldProperties>();
        field.mIsReadOnly = readOnly;

        if (readOnly) {
            field.mSetFieldCallback = [nameStr](ValueObject*, const Value&) -> bool {
                Tools::errorf("Error: Field '%s' is read-only!\n", nameStr.c_str());
                return false;
            };
        }

        if constexpr (std::is_same_v<CleanType, Value>) {
            field.mGetFieldCallback = [members...](ValueObject* self, Value& ret) -> bool {
                if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
                ret = resolveMemberChain(*static_cast<Class*>(self), members...);
                return true;
            };

            if (!readOnly) {
                field.mSetFieldCallback = [members...](ValueObject* self, const Value& val) -> bool {
                    if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
                    resolveMemberChain(*static_cast<Class*>(self), members...) = val;
                    return true;
                };

                field.mGetFieldPtrCallback = [members...](ValueObject* self) -> Value* {
                    if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return nullptr;
                    return &resolveMemberChain(*static_cast<Class*>(self), members...);
                };
            }
        } else {
            field.mGetFieldCallback = [members...](ValueObject* self, Value& ret) -> bool {
                if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
                ret = ValueConverter<CleanType>::toValue(resolveMemberChain(*static_cast<Class*>(self), members...));
                return true;
            };

            if (!readOnly) {
                field.mSetFieldCallback = [members...](ValueObject* self, const Value& val) -> bool {
                    if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
                    if (!ValueConverter<CleanType>::check(val)) return false;
                    resolveMemberChain(*static_cast<Class*>(self), members...) = ValueConverter<CleanType>::fromValue(val);
                    return true;
                };
            }
        }

        prop.RegisterAtType(typeID);
    }

    // // // template<typename Class, typename... Members>
    // // // requires (sizeof...(Members) >= 1)
    // // // void RegisterAutoFieldImpl(
    // // //     int typeID,
    // // //     std::string_view fieldName,
    // // //     bool readOnly,
    // // //     std::string_view help,
    // // //     Members... members
    // // // ) {
    // // //     using CleanType = ResolvedFieldType<Class, Members...>;
    // // //
    // // //     std::string nameStr(fieldName);
    // // //     std::string sig = buildFieldSignature<CleanType>(fieldName, readOnly);
    // // //     std::string fullHelp = help.empty() ? sig : (sig + " - " + std::string(help));
    // // //
    // // //     ValueObjectProperty prop;
    // // //     prop.mSymbolId   = SymbolTable::insert(nameStr);
    // // //     prop.mIsMethod   = false;
    // // //     prop.mIsReadOnly = readOnly;
    // // //     prop.mHelpId    = StringTable::insert(fullHelp);
    // // //
    // // //
    // // //     if constexpr (std::is_same_v<CleanType, Value>) {
    // // //         prop.mGetFieldCallback = [members...](ValueObject* self, Value& ret) -> bool {
    // // //             if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
    // // //             ret = resolveMemberChain(*static_cast<Class*>(self), members...);
    // // //             return true;
    // // //         };
    // // //
    // // //         if (!readOnly) {
    // // //             prop.mSetFieldCallback = [members...](ValueObject* self, const Value& val) -> bool {
    // // //                 if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
    // // //                 resolveMemberChain(*static_cast<Class*>(self), members...) = val;
    // // //                 return true;
    // // //             };
    // // //
    // // //             prop.mGetFieldPtrCallback = [members...](ValueObject* self) -> Value* {
    // // //                 if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return nullptr;
    // // //                 return &resolveMemberChain(*static_cast<Class*>(self), members...);
    // // //             };
    // // //         } else {
    // // //             // prop.mGetFieldPtrCallback = [](ValueObject*) -> Value* { return nullptr; };
    // // //             std::string fieldStr(fieldName);
    // // //             prop.mSetFieldCallback = [fieldStr](ValueObject*, const Value&) -> bool {
    // // //                 Tools::errorf("Error: Field '%s' is read-only!\n", fieldStr.c_str());
    // // //                 return false;
    // // //             };
    // // //         }
    // // //     } else {
    // // //         prop.mGetFieldCallback = [members...](ValueObject* self, Value& ret) -> bool {
    // // //             if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
    // // //             ret = ValueConverter<CleanType>::toValue(resolveMemberChain(*static_cast<Class*>(self), members...));
    // // //             return true;
    // // //         };
    // // //
    // // //         if (!readOnly) {
    // // //             prop.mSetFieldCallback = [members...](ValueObject* self, const Value& val) -> bool {
    // // //                 if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
    // // //                 if (!ValueConverter<CleanType>::check(val)) return false;
    // // //                 resolveMemberChain(*static_cast<Class*>(self), members...) = ValueConverter<CleanType>::fromValue(val);
    // // //                 return true;
    // // //             };
    // // //         } else {
    // // //             std::string fieldStr(fieldName);
    // // //             prop.mSetFieldCallback = [fieldStr](ValueObject*, const Value&) -> bool {
    // // //                 Tools::errorf("Error: Field '%s' is read-only!\n", fieldStr.c_str());
    // // //                 return false;
    // // //             };
    // // //         }
    // // //         // // prop.mGetFieldPtrCallback = [](ValueObject*) -> Value* {
    // // //         // //     return nullptr;
    // // //         // // };
    // // //     }
    // // //
    // // //     prop.RegisterAtType(typeID);
    // // // }
    template<typename Class, typename FieldType>
    void RegisterAutoField(
        int typeID,
        std::string_view fieldName,
        FieldType Class::*member,
        bool readOnly = false,
        std::string_view help = ""
    ) {
        RegisterAutoFieldImpl<Class>(typeID, fieldName, readOnly, help, member);
    }

    template<typename Class, typename SubStruct, typename FieldType>
    void RegisterAutoField(
        int typeID,
        std::string_view fieldName,
        SubStruct Class::*member,
        FieldType SubStruct::*subMember,
        bool readOnly = false,
        std::string_view help = ""
    ) {
        RegisterAutoFieldImpl<Class>(typeID, fieldName, readOnly, help, member, subMember);
    }

    template<typename Class, typename SubStruct1, typename SubStruct2, typename FieldType>
    void RegisterAutoField(
        int typeID,
        std::string_view fieldName,
        SubStruct1 Class::*member,
        SubStruct2 SubStruct1::*subMember,
        FieldType SubStruct2::*subMember2,
        bool readOnly = false,
        std::string_view help = ""
    ) {
        RegisterAutoFieldImpl<Class>(typeID, fieldName, readOnly, help, member, subMember, subMember2);
    }

    #define REGISTER_MEMBER_PATH_1(Obj, m1) &Obj::m1
    #define REGISTER_MEMBER_PATH_2(Obj, m1, m2) &Obj::m1, &decltype(Obj::m1)::m2
    #define REGISTER_MEMBER_PATH_3(Obj, m1, m2, m3) &Obj::m1, &decltype(Obj::m1)::m2, &decltype(decltype(Obj::m1)::m2)::m3

    #define GET_FIELD_MACRO(_1, _2, _3, _4, NAME, ...) NAME
    #define PATH(...) GET_FIELD_MACRO(__VA_ARGS__, REGISTER_MEMBER_PATH_3, REGISTER_MEMBER_PATH_2, REGISTER_MEMBER_PATH_1)(__VA_ARGS__)


    //------------------------------------------------------------------------------
    // Object Field as getter/setter property
    //------------------------------------------------------------------------------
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

        using CleanRet = std::decay_t<Ret>;
        bool isReadOnly = (setter == nullptr);

        std::string nameStr(propName);
        std::string sig = buildFieldSignature<CleanRet>(propName, isReadOnly);
        std::string fullHelp = help.empty() ? sig : (sig + " - " + std::string(help));

        ValueObjectProperty prop;
        prop.mSymbolId = SymbolTable::insert(nameStr);
        prop.mHelpId   = StringTable::insert(fullHelp);

        auto& field = prop.props.emplace<FieldProperties>();
        field.mIsReadOnly = isReadOnly;

        // -- Getter --
        field.mGetFieldCallback = [getter](ValueObject* self, Value& ret) -> bool {
            if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
            Class* typedSelf = static_cast<Class*>(self);
            ret = ValueConverter<CleanRet>::toValue((typedSelf->*getter)());
            return true;
        };

        // -- Setter --
        if (setter != nullptr) {
            field.mSetFieldCallback = [setter](ValueObject* self, const Value& val) -> bool {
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
        }

        field.mGetFieldPtrCallback = [](ValueObject*) -> Value* {
            return nullptr;
        };

        prop.RegisterAtType(typeID);
    }

    // // template<typename Class, typename Ret, typename SetterRet, typename SetterArg>
    // // void RegisterAutoProperty(
    // //     int typeID,
    // //     std::string_view propName,
    // //     Ret(Class::*getter)() const,
    // //                           SetterRet(Class::*setter)(SetterArg),
    // //                           std::string_view help = ""
    // // ) {
    // //     static_assert(std::is_void_v<SetterRet> || std::is_same_v<SetterRet, bool>,
    // //                   "only void or bool as setter return type allowed");
    // //
    // //     using CleanRet = std::decay_t<Ret>;
    // //     bool isReadOnly = (setter == nullptr);
    // //
    // //     // Automatische Signatur generieren (z.B. "float length [readonly]")
    // //     std::string nameStr(propName);
    // //     std::string sig = buildFieldSignature<CleanRet>(propName, isReadOnly);
    // //     std::string fullHelp = help.empty() ? sig : (sig + " - " + std::string(help));
    // //
    // //     ValueObjectProperty prop;
    // //     prop.mSymbolId   = SymbolTable::insert(nameStr);
    // //     prop.mIsMethod   = false;
    // //     prop.mIsReadOnly = isReadOnly;
    // //     prop.mHelpId    = StringTable::insert(fullHelp);
    // //
    // //
    // //     // -- Getter --
    // //     prop.mGetFieldCallback = [getter](ValueObject* self, Value& ret) -> bool {
    // //         if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
    // //         Class* typedSelf = static_cast<Class*>(self);
    // //         ret = ValueConverter<std::decay_t<Ret>>::toValue((typedSelf->*getter)());
    // //         return true;
    // //     };
    // //
    // //     // -- Setter --
    // //     if (setter != nullptr) {
    // //         prop.mSetFieldCallback = [setter](ValueObject* self, const Value& val) -> bool {
    // //             if (!self || !self->isA(UserObjectTraits<Class>::getTypeID())) return false;
    // //             using CleanArg = std::decay_t<SetterArg>;
    // //             if (!ValueConverter<CleanArg>::check(val)) return false;
    // //
    // //             Class* typedSelf = static_cast<Class*>(self);
    // //             if constexpr (std::is_same_v<SetterRet, bool>) {
    // //                 return (typedSelf->*setter)(ValueConverter<CleanArg>::fromValue(val));
    // //             } else {
    // //                 (typedSelf->*setter)(ValueConverter<CleanArg>::fromValue(val));
    // //                 return true;
    // //             }
    // //         };
    // //
    // //         prop.mGetFieldPtrCallback = [](ValueObject*) -> Value* {
    // //             return nullptr;
    // //         };
    // //     } else {
    // //         prop.mGetFieldPtrCallback = [](ValueObject*) -> Value* {
    // //             return nullptr;
    // //         };
    // //     }
    // //
    // //     prop.RegisterAtType(typeID);
    // // }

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
    // Constants
    //------------------------------------------------------------------------------
    template<typename T>
    inline U32 RegisterAutoConstant(std::string_view name, const T& value) {
        using Decayed = std::decay_t<T>;
        using CleanType = std::conditional_t<std::is_same_v<Decayed, char*>, const char*, Decayed>;

        std::string nameStr(name);
        Value scriptVal = ValueConverter<CleanType>::toValue(value);
        return FunctionMap::RegisterConstants(nameStr, scriptVal);
    }




}// namespace DreiZehn

//------------------------------------------------------------------------------
// Class Macro
//------------------------------------------------------------------------------
// when called outside namespace
#define IMPLEMENT_DREIZEHN_CLASS(type,id) \
template<> \
struct DreiZehn::UserObjectTraits<type> { \
    static int getTypeID() { return id; } \
};

// when called inside namespace
#define IMPLEMENT_CLASS(type,id) \
template<> \
struct UserObjectTraits<type> { \
    static int getTypeID() { return id; } \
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
// REGISTER_METHOD(Sprite, setPosition, (0.0f), "Sprite_setPosition(sprite, x, y, [z=0])");
// REGISTER_METHOD(Sprite, getX, (), "Sprite_getX(sprite)");


// // #define REGISTER_METHOD(className, methodName, defaults, usage) \
// // RegisterAutoFunction(#className "_" #methodName, &className::methodName, std::make_tuple defaults, usage)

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


#define DEFINE_ASSIGN_METHOD(className, methodName, args, defaults, usage) \
static Value* _assign_##className##_##methodName args; \
struct _reg_assign_##className##_##methodName { \
    _reg_assign_##className##_##methodName() { \
        RegisterAutoAssignMethodFromStatic( \
        UserObjectTraits<className>::getTypeID(), \
        #methodName, \
        &_assign_##className##_##methodName, \
        std::make_tuple defaults, \
        usage \
        ); \
    } \
}; \
static _reg_assign_##className##_##methodName _inst_assign_##className##_##methodName; \
static Value* _assign_##className##_##methodName args

//------------------------------------------------------------------------------
// Constants:
//------------------------------------------------------------------------------

#define REGISTER_AUTO_CONST(constName) RegisterAutoConstant(#constName, constName)


