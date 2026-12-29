//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#pragma once
#include <tuple>
#include <array>
#include <utility>
#include <type_traits>
#include <string_view>
#include <variant>
#include <optional>

#include "core/Value.h"
#include "core/ValueObject.h"

#include "BaseTypeTraits.h"

namespace DreiZehn {

    template<>
    struct ValueConverter<Value> {
        static constexpr std::string_view typeName = "Value";
        static bool check(const Value&) { return true; }
        static Value fromValue(const Value& v) { return v; }
        static Value toValue(const Value& v) { return v; }
    };

// ------------- Pointer  ----------------
    template<typename T>
    struct ValidPtr {
        T* ptr = nullptr;
        ValidPtr(T* p) : ptr(p) {}
        operator T*() const { return ptr; }
    };

    template<typename T>
    concept CompleteType = requires { sizeof(T); };

    template<typename T>
    requires CompleteType<T> && std::is_base_of_v<ValueObject, T>
    struct ValueConverter<ValidPtr<T*>> {
        static std::string getTypeName() {
            return ValueConverter<T*>::getTypeName();
        }

        static bool isValidReturn(const ValidPtr<T*>& val) {
            return val.ptr != nullptr;
        }

        static Value toValue(const ValidPtr<T*>& val) {
            return ValueConverter<T*>::toValue(val.ptr);
        }
    };





// ------------- FLOAT ----------------
template<typename T>
struct ValueConverter<T, std::enable_if_t<std::is_floating_point_v<T>>> {
    static constexpr std::string_view typeName = "float";
    static bool check(const Value& v) {
        return true; // ACCEPT ALL!
        // return v.isNumber();
    }
    static T fromValue(const Value& v) {
        return static_cast<T>(v.getDouble());
    }
    static Value toValue(T val) {
        return Value(static_cast<double>(val));
    }
};


// ------------- BOOL ----------------
template<>
struct ValueConverter<bool> {
    static constexpr std::string_view typeName = "bool";
    static bool check(const Value& v) {
        return true; //ACCEPT ALL
        // return v.isInt();
    }
    static bool fromValue(const Value& v) {
        return v.getBool();
    }
    static Value toValue(bool val) {
        return Value(val);
    }
};

// ------------- INT ----------------
template<typename T>
struct ValueConverter<T, std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<T, bool>>> {
    static constexpr std::string_view typeName = "int";

    static bool check(const Value& v) {
        return true; // ACCEPT ALL!
        // return v.isInt() || v.isDouble();
    }

    static T fromValue(const Value& v) {
        if constexpr (std::is_unsigned_v<T>) {
            if (v.isInt()) {
                return static_cast<T>(static_cast<uint32_t>(v.getInt()));
            }
            return static_cast<T>(static_cast<uint32_t>(static_cast<int64_t>(v.getDouble())));
        } else {
            if (v.isInt()) {
                return static_cast<T>(v.getInt());
            }
            return static_cast<T>(static_cast<int64_t>(v.getDouble()));
        }
    }

    static Value toValue(T val) {
        if constexpr (std::is_same_v<T, uint8_t> || std::is_same_v<T, uint32_t>) {
            return Value(val);
        } else if constexpr (std::is_unsigned_v<T>) {
            return Value(static_cast<uint32_t>(val));
        } else {
            return Value(static_cast<int32_t>(val));
        }
    }
};

// -------------------------------------------------------------------------
// enums like SDL_AudioSpec::format
// -------------------------------------------------------------------------
template<typename T>
struct ValueConverter<T, std::enable_if_t<std::is_enum_v<T>>> {
    using Underlying = std::underlying_type_t<T>;
    static constexpr std::string_view typeName = "int";

    static bool check(const Value& v) {
        return ValueConverter<Underlying>::check(v);
    }

    static T fromValue(const Value& v) {
        return static_cast<T>(ValueConverter<Underlying>::fromValue(v));
    }

    static Value toValue(T val) {
        return ValueConverter<Underlying>::toValue(static_cast<Underlying>(val));
    }
};

// ------------- SHARED_PTR  ----------------
template<typename T>
struct ValueConverter<std::shared_ptr<T>, std::enable_if_t<!std::is_base_of_v<ValueObject, T>>> {
    static std::string getTypeName() {
        if constexpr (requires { ValueConverter<T>::getTypeName(); }) {
            return std::string(ValueConverter<T>::getTypeName());
        } else {
            return std::string(ValueConverter<T>::typeName);
        }
    }

    static bool check(const Value& v) {
        if (v.isNaN()) {
            return true;
        }
        return ValueConverter<T>::check(v);
    }

    static std::shared_ptr<T> fromValue(const Value& v) {
        if (v.isNaN()) {
            return nullptr;
        }
        return std::make_shared<T>(ValueConverter<T>::fromValue(v));
    }

    static Value toValue(const std::shared_ptr<T>& ptr) {
        if (!ptr) {
            return NaNValue;
        }
        return ValueConverter<T>::toValue(*ptr);
    }
};

// ------------- String ----------------
template<>
struct ValueConverter<std::string> {
    static constexpr std::string_view typeName = "string";
    static bool check(const Value& v) { return v.isString(); }
    static std::string fromValue(const Value& v) { return v.getStringRef(); }
    static Value toValue(const std::string& val) { return Value(val); }
};

// ------------- String_view ----------------
template<>
struct ValueConverter<std::string_view> {
    static constexpr std::string_view typeName = "string";
    static bool check(const Value& v) { return v.isString(); }
    static std::string_view fromValue(const Value& v) { return v.getStringRef(); }
    static Value toValue(std::string_view val) { return Value(std::string(val)); }
};

// ------------- const char* ----------------
template<>
struct ValueConverter<const char*> {
    static constexpr std::string_view typeName = "const char*";
    static bool check(const Value& v) { return v.isString(); }
    static const char* fromValue(const Value& v) { return v.getStringChars(); }
    static Value toValue(const char* val) { return val ? Value(std::string(val)) : Value(std::string("")); }
};


// ------------- char ----------------
template<>
struct ValueConverter<char> {
    static constexpr std::string_view typeName = "char";
    static bool check(const Value& v) { return v.isString(); }
    static char fromValue(const Value& v) {
        const std::string& str = v.getStringRef();
        if (str.empty()) return ' ';
        return v.getStringRef()[0];
    }
    static Value toValue(char val) { return Value(std::string(1,val));}
};
// -----------------------------------------------------------------------------
// Object moved here
// -----------------------------------------------------------------------------
// ----------- Classes:
// NOTE Example register:

//     template<>
//     struct UserObjectTraits<VectorObject> {
//         static int getTypeID() { return TypeVectorObject; }
//     };
//
//     void RegisterVectorMethods() {
//         RegisterAutoMethod(TypeVectorObject, "push", &VectorObject::push, {},
//                            "push a value to the end of the Vector and return the Vector. @param Value");
//
//         RegisterAutoMethod(TypeVectorObject, "indexOf", &VectorObject::indexOf, std::make_tuple(0),
//                            "find index of value. @param Value @param startIndex=0");
//
//         RegisterAutoMethod(TypeVectorObject, "size", &VectorObject::size, {},
//                            "returns the number of elements");
//     }


// -----------------------------------------------------------------------------
template<typename T>
requires requires { sizeof(T); } && std::is_base_of_v<ValueObject, T>
struct ValueConverter<T*> {
    static std::string getTypeName() {
        using CleanT = std::remove_cv_t<T>;
        int id = UserObjectTraits<CleanT>::getTypeID();
        return GetObjectTypeNameByTypeId(id);
    }

    static bool check(const Value& v) {
        if (!v.isObjectPointer()) return false;
        ValueObject* obj = v.asPointerObject();
        if (!obj) return false;
        if constexpr (std::is_same_v<T, ValueObject>) {
            return true;
        } else {
            return obj->isA(UserObjectTraits<T>::getTypeID());
        }
    }
    static T* fromValue(const Value& v) {
        return static_cast<T*>(v.asPointerObject());
    }
    static Value toValue(T* ptr) {
        return ptr ? Value(static_cast<ValueObject*>(ptr)) : NaNValue;
    }
};

// ---------------- NOTE raw Pointer test again --------
template<>
struct ValueConverter<void*> {
    static bool check(const Value& v) { return v.isRawPointer(); }
    static void* fromValue(const Value& v) { return v.getPointer(); }
    static Value toValue(void* ptr) { return Value(Unsafe{}, ptr); }
};
// -------------------------------------------------------------------------
// ValueSpan
// -------------------------------------------------------------------------
template<size_t Min = 0, size_t Max = 999>
struct RangeValueSpan {
    ValueSpan span;
    operator ValueSpan() const { return span; }

    size_t size() const { return span.size(); }
    bool empty() const { return span.empty(); }
    const Value& operator[](size_t i) const { return span[i]; }
    auto begin() const { return span.begin(); }
    auto end() const { return span.end(); }
};

template<size_t Min, size_t Max>
struct ValueConverter<RangeValueSpan<Min, Max>> {
    static constexpr std::string_view typeName = "Values";
    static constexpr bool is_variadic = true;
    static constexpr uint32_t min_variadic = Min;
    static constexpr uint32_t max_variadic = Max;

    static bool check(ValueSpan remainingArgs) {
        return remainingArgs.size() >= Min && remainingArgs.size() <= Max;
    }

    static RangeValueSpan<Min, Max> fromValue(ValueSpan remainingArgs) {
        return { remainingArgs };
    }
};
template<>
struct ValueConverter<ValueSpan> : ValueConverter<RangeValueSpan<0, 999>> {
    static ValueSpan fromValue(ValueSpan remainingArgs) { return remainingArgs; }
};

template<typename T>
struct is_variadic_converter : std::false_type {};

template<typename T>
requires requires { T::is_variadic; }
struct is_variadic_converter<T> : std::bool_constant<T::is_variadic> {};

template<typename... Args>
struct VariadicInfo {
    static constexpr bool has_variadic = false;
    static constexpr uint32_t min_extra = 0;
    static constexpr uint32_t max_extra = 0;
};

// ValueSpan
template<typename Tuple>
struct TupleVariadicInfo;

template<typename... Args>
struct TupleVariadicInfo<std::tuple<Args...>> : VariadicInfo<Args...> {};


template<typename... Args>
requires (sizeof...(Args) > 0)
struct VariadicInfo<Args...> {
    using LastArg = std::remove_cvref_t<std::tuple_element_t<sizeof...(Args) - 1, std::tuple<Args...>>>;
    using Conv = ValueConverter<LastArg>;

    static constexpr bool has_variadic = is_variadic_converter<Conv>::value;
    static constexpr uint32_t min_extra = []() {
        if constexpr (has_variadic) return Conv::min_variadic;
        else return 0u;
    }();
        static constexpr uint32_t max_extra = []() {
            if constexpr (has_variadic) return Conv::max_variadic;
            else return 0u;
        }();
};

// -------------------------------------------------------------------------
// auto Signature
// -------------------------------------------------------------------------
template<>
struct ValueConverter<void> {
    static constexpr std::string_view typeName = "void";
};

template<typename T>
std::string getScriptTypeName() {
    using CleanT = std::remove_cvref_t<T>;
    using Conv = ValueConverter<CleanT>;

    if constexpr (requires { Conv::getTypeName(); }) {
        return std::string(Conv::getTypeName());
    } else if constexpr (requires { Conv::typeName; }) {
        return std::string(Conv::typeName);
    } else {
        return "any";
    }
}

template<typename Ret, typename ArgsTuple, size_t NumDefaults, size_t... Is>
std::string buildSignatureImpl(std::string_view funcName, std::index_sequence<Is...>) {
    constexpr size_t totalArgs = std::tuple_size_v<ArgsTuple>;
    using VInfo = TupleVariadicInfo<ArgsTuple>;
    constexpr size_t baseArgs = VInfo::has_variadic ? (totalArgs - 1) : totalArgs;
    constexpr size_t defaultOffset = baseArgs - NumDefaults;

    std::string res = getScriptTypeName<Ret>();
    res += " ";
    res += funcName;
    res += "(";

    bool first = true;
    auto appendParam = [&]<size_t I>() {
        if (!first) res += ", ";
        first = false;

        using ParamT = std::tuple_element_t<I, ArgsTuple>;
        using CleanT = std::remove_cvref_t<ParamT>;

        if constexpr (is_variadic_converter<ValueConverter<CleanT>>::value) {
            res += getScriptTypeName<CleanT>();
            res += " [" + std::to_string(VInfo::min_extra) + ".." + std::to_string(VInfo::max_extra) + "]";
        } else {
            bool isOptional = (I >= defaultOffset);
            if (isOptional) res += "[";
            res += getScriptTypeName<CleanT>();
            if (isOptional) res += "]";
        }
    };

    (appendParam.template operator()<Is>(), ...);
    res += ")";
    return res;
}

// template<typename Ret, typename ArgsTuple, size_t NumDefaults>
// std::string buildSignature(std::string_view funcName) {
//     constexpr size_t totalArgs = std::tuple_size_v<ArgsTuple>;
//     return buildSignatureImpl<Ret, ArgsTuple, NumDefaults>(funcName, std::make_index_sequence<totalArgs>{});
// }

// -------------------------------------------------------------------------
// TypeRange with Variant
// -------------------------------------------------------------------------
template<typename... Ts>
struct ValueConverter<std::variant<Ts...>> {
    static std::string getTypeName() {
        std::string res;
        bool first = true;
        ((res += (first ? (first = false, "") : " | ") + getScriptTypeName<Ts>()), ...);
        return res;
    }

    static bool check(const Value& v) {
        return (ValueConverter<Ts>::check(v) || ...);
    }

    static std::variant<Ts...> fromValue(const Value& v) {
        std::optional<std::variant<Ts...>> result;
        auto tryType = [&]<typename T>() {
            if (!result && ValueConverter<T>::check(v)) {
                result = ValueConverter<T>::fromValue(v);
            }
        };
        (tryType.template operator()<Ts>(), ...);
        return *result;
    }
};


// -------------------------------------------------------------------------
// TypedRangeSpan using default parameters
// Example : void sum(TypedRangeSpan<int, 2, 10> nums)
// -------------------------------------------------------------------------
template<typename T, size_t Min = 0, size_t Max = 999>
struct TypedRangeSpan {
    std::vector<T> values;

    size_t size() const { return values.size(); }
    bool empty() const { return values.empty(); }
    const T& operator[](size_t i) const { return values[i]; }
    auto begin() const { return values.begin(); }
    auto end() const { return values.end(); }
};

template<typename T, size_t Min, size_t Max>
struct ValueConverter<TypedRangeSpan<T, Min, Max>> {
    static constexpr bool is_variadic = true;
    static constexpr uint32_t min_variadic = Min;
    static constexpr uint32_t max_variadic = Max;

    static std::string getTypeName() {
        return getScriptTypeName<T>() + "...";
    }

    static bool check(ValueSpan remainingArgs) {
        if (remainingArgs.size() < Min || remainingArgs.size() > Max) {
            return false;
        }
        for (const auto& v : remainingArgs) {
            if (!ValueConverter<T>::check(v)) {
                return false;
            }
        }
        return true;
    }

    static TypedRangeSpan<T, Min, Max> fromValue(ValueSpan remainingArgs) {
        TypedRangeSpan<T, Min, Max> res;
        res.values.reserve(remainingArgs.size());
        for (const auto& v : remainingArgs) {
            res.values.push_back(ValueConverter<T>::fromValue(v));
        }
        return res;
    }
};



// -------------------------------------------------------------------------
template<typename T, size_t Min = 0, size_t Max = 16>
struct TypedRangeArray {
    static_assert(Min <= Max, "Min must be less than or equal to Max");
    static_assert(Max <= 64, "Max too large for stack allocation, use RangeValueSpan or increase limit");

    std::array<T, Max> values{};
    size_t count = 0;

    size_t size() const noexcept { return count; }
    bool empty() const noexcept { return count == 0; }
    const T& operator[](size_t i) const noexcept { return values[i]; }
    T& operator[](size_t i) noexcept { return values[i]; }

    auto begin() const noexcept { return values.begin(); }
    auto end() const noexcept { return values.begin() + count; }

    std::span<const T> toSpanConst() const noexcept {
        return { values.data(), count };
    }
};

template<typename T, size_t Min, size_t Max>
struct ValueConverter<TypedRangeArray<T, Min, Max>> {
    static constexpr bool is_variadic = true;
    static constexpr uint32_t min_variadic = Min;
    static constexpr uint32_t max_variadic = Max;

    static std::string getTypeName() {
        return getScriptTypeName<T>() + "...";
    }

    static bool check(ValueSpan remainingArgs) {
        if (remainingArgs.size() < Min || remainingArgs.size() > Max) {
            return false;
        }
        for (const auto& v : remainingArgs) {
            if (!ValueConverter<T>::check(v)) {
                return false;
            }
        }
        return true;
    }

    static TypedRangeArray<T, Min, Max> fromValue(ValueSpan remainingArgs) {
        TypedRangeArray<T, Min, Max> res;
        res.count = remainingArgs.size();
        for (size_t i = 0; i < res.count; ++i) {
            res.values[i] = ValueConverter<T>::fromValue(remainingArgs[i]);
        }
        return res;
    }
};

// ------------- OPTIONAL ----------------
template<typename T>
struct ValueConverter<std::optional<T>> {
    static std::string getTypeName() {
        if constexpr (requires { ValueConverter<T>::getTypeName(); }) {
            return std::string(ValueConverter<T>::getTypeName());
        } else {
            return std::string(ValueConverter<T>::typeName);
        }
    }

    static bool check(const Value& v) {
        if (v == NaNValue) {
            return true;
        }
        return ValueConverter<T>::check(v);
    }

    static std::optional<T> fromValue(const Value& v) {
        if (v == NaNValue) {
            return std::nullopt;
        }
        return ValueConverter<T>::fromValue(v);
    }

    static Value toValue(const std::optional<T>& val) {
        if (!val.has_value()) {
            return NaNValue;
        }
        return ValueConverter<T>::toValue(*val);
    }
};

// -------------------------------------------------------------------------
// default parameters
// -------------------------------------------------------------------------

template<typename T>
std::string formatDefaultValue(const T& val) {
    using CleanT = std::remove_cvref_t<T>;
    if constexpr (std::is_same_v<CleanT, bool>) {
        return val ? "true" : "false";
    } else if constexpr (std::is_arithmetic_v<CleanT>) {
        return std::to_string(val);
    } else if constexpr (std::is_convertible_v<CleanT, std::string_view>) {
        return "\"" + std::string(val) + "\"";
    } else if constexpr (std::is_pointer_v<CleanT>) {
        return val == nullptr ? "null" : "Object";
    } else {
        return "?";
    }
}

template<typename Ret, typename ArgsTuple, typename DefaultsTuple, size_t... Is>
std::string buildSignatureImpl(std::string_view funcName, const DefaultsTuple& defaults, std::index_sequence<Is...>) {
    constexpr size_t totalArgs = std::tuple_size_v<ArgsTuple>;
    constexpr size_t numDefaults = std::tuple_size_v<DefaultsTuple>;
    using VInfo = TupleVariadicInfo<ArgsTuple>;
    constexpr size_t baseArgs = VInfo::has_variadic ? (totalArgs - 1) : totalArgs;
    constexpr size_t defaultOffset = baseArgs - numDefaults;

    std::string res = getScriptTypeName<Ret>();
    res += " ";
    res += funcName;
    res += "(";

    bool first = true;
    auto appendParam = [&]<size_t I>() {
        if (!first) res += ", ";
        first = false;

        using ParamT = std::tuple_element_t<I, ArgsTuple>;
        using CleanT = std::remove_cvref_t<ParamT>;

        if constexpr (is_variadic_converter<ValueConverter<CleanT>>::value) {
            res += getScriptTypeName<CleanT>();
            res += " [" + std::to_string(VInfo::min_extra) + ".." + std::to_string(VInfo::max_extra) + "]";
        } else {
            if constexpr (numDefaults > 0 && I >= defaultOffset) {
                res += "[";
                res += getScriptTypeName<CleanT>();
                res += " = ";
                res += formatDefaultValue(std::get<I - defaultOffset>(defaults));
                res += "]";
            } else {
                res += getScriptTypeName<CleanT>();
            }
        }
    };

    (appendParam.template operator()<Is>(), ...);
    res += ")";
    return res;
}

template<typename Ret, typename ArgsTuple, typename DefaultsTuple>
std::string buildSignature(std::string_view funcName, const DefaultsTuple& defaults) {
    constexpr size_t totalArgs = std::tuple_size_v<ArgsTuple>;
    return buildSignatureImpl<Ret, ArgsTuple>(funcName, defaults, std::make_index_sequence<totalArgs>{});
}

template<typename Ret, typename ArgsTuple>
std::string buildSignature(std::string_view funcName) {
    return buildSignature<Ret, ArgsTuple>(funcName, std::tuple<>{});
}

template<typename FieldType>
std::string buildFieldSignature(std::string_view fieldName, bool readOnly) {
    std::string res = getScriptTypeName<FieldType>();
    res += " ";
    res += fieldName;
    if (readOnly) {
        res += " [readonly]";
    }
    return res;
}




} // namespace DreiZehn
