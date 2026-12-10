//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
#pragma once
#include <tuple>
#include <utility>
#include <type_traits>
#include <string_view>

#include "core/Value.h"
#include "core/ValueObject.h"

#include "BaseTypeTraits.h"

namespace DreiZehn {

    template<>
    struct ValueConverter<Value> {
        static bool check(const Value&) { return true; }
        static Value fromValue(const Value& v) { return v; }
        static Value toValue(const Value& v) { return v; }
    };

// ------------- FLOAT ----------------
template<typename T>
struct ValueConverter<T, std::enable_if_t<std::is_floating_point_v<T>>> {
    static bool check(const Value& v) {
        return v.isNumber();
    }
    static T fromValue(const Value& v) {
        return static_cast<T>(v.getFloat());
    }
    static Value toValue(T val) {
        return Value(static_cast<double>(val));
    }
};


// ------------- BOOL ----------------
template<>
struct ValueConverter<bool> {
    static bool check(const Value& v) {
        return v.isInt();
    }
    static bool fromValue(const Value& v) {
        return v.getInt() != 0;
    }
    static Value toValue(bool val) {
        return Value(val);
    }
};

// ------------- INT ----------------
template<typename T>
struct ValueConverter<T, std::enable_if_t<std::is_integral_v<T> && !std::is_same_v<T, bool>>> {
    static bool check(const Value& v) { return v.isInt(); }
    static T fromValue(const Value& v) {
        if constexpr (std::is_unsigned_v<T>) {
            return static_cast<T>(static_cast<uint32_t>(v.getInt()));
        } else {
            return static_cast<T>(v.getInt());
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

// ------------- String ----------------
template<>
struct ValueConverter<std::string> {
    static bool check(const Value& v) { return v.isString(); }
    static std::string fromValue(const Value& v) { return v.getStringRef(); }
    static Value toValue(const std::string& val) { return Value(val); }
};

// ------------- String_view ----------------
template<>
struct ValueConverter<std::string_view> {
    static bool check(const Value& v) { return v.isString(); }
    static std::string_view fromValue(const Value& v) { return v.getStringRef(); }
    static Value toValue(std::string_view val) { return Value(std::string(val)); }
};

template<>
// ------------- const char* ----------------
struct ValueConverter<const char*> {
    static bool check(const Value& v) { return v.isString(); }
    static const char* fromValue(const Value& v) { return v.getStringChars(); }
    static Value toValue(const char* val) { return val ? Value(std::string(val)) : Value(std::string("")); }
};


// ------------- Raw pointer  ----------------
// template<>
// struct ValueConverter<void*> {
//     static bool check(const Value& v) { return v.isRawPointer(); }
//     static void* fromValue(const Value& v) { return v.getPointer(); }
//     static Value toValue(void* ptr) { return Value(ptr); }
// };

// ------------- Raw pointer again ;)  ----------------
// // TAG_RAW_PTR
// template<typename T>
// struct ValueConverter<T*, std::enable_if_t<!std::is_base_of_v<ValueObject, T> && !std::is_same_v<std::remove_const_t<T>, char>>> {
//     static bool check(const Value& v) { return v.isRawPointer(); }
//     static T* fromValue(const Value& v) { return static_cast<T*>(v.getPointer()); }
//     static Value toValue(T* ptr) { return Value(static_cast<void*>(ptr)); }
// };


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
struct ValueConverter<T*, std::enable_if_t<std::is_base_of_v<ValueObject, T>>> {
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



// ---------------------------------------------------------------------


template<typename T>
using CleanStructType = std::remove_cvref_t<std::remove_pointer_t<T>>;

template<typename T>
struct ValueConverter<T, std::void_t<decltype(NativeStructTraits<CleanStructType<T>>::getTypeID())>> {
    using BaseT = CleanStructType<T>;

    static bool check(const Value& v) {
        return v.isNativeStruct(NativeStructTraits<BaseT>::getTypeID());
    }

    // --- By-Value ---
    static Value toValue(const BaseT& obj) {
        uint32_t id = NativeStructTraits<BaseT>::getStorage().add(obj);
        return Value(NativeStructTraits<BaseT>::getTypeID(), id);
    }

    // --- By-Pointer ---
    static Value toValue(BaseT* ptr) {
        if (!ptr) return Value();
        uint32_t id = NativeStructTraits<BaseT>::getStorage().add(*ptr);
        return Value(NativeStructTraits<BaseT>::getTypeID(), id);
    }

    // --- from both ----
    static T fromValue(const Value& v) {
        uint32_t id = static_cast<uint32_t>(v.getNativeStruct());
        BaseT* ptr = NativeStructTraits<BaseT>::getStorage().get(id);

        if constexpr (std::is_pointer_v<T>) {
            return ptr;
        } else {
            //TODO Error-Handling/Assert
            return *ptr;
        }
    }
};


} // namespace DreiZehn
