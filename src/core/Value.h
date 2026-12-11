//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// NaN Boxing Value
//-----------------------------------------------------------------------------
#pragma once

#include <iostream>
#include <cstdint>
#include <bit>
#include <cassert>

#include "ValueObject.h"
// #include "templates/NativeStructs.h"
#include "Globals.h"
#include <cmath>

namespace DreiZehn{



enum class ValueType : uint8_t {
    Double,
    Int,
    ObjectPointer,
    ValuePointer,
    StringId,
    NativeStruct,
    FunctionId,
    DUMMY_7,
    ANY,
    NONE
};




constexpr uint64_t QNAN_MASK        = 0x7FF8000000000000ULL;
constexpr uint64_t TAG_INT          = 0x0001000000000000ULL; // 1 (binary 001) =>  Integer
constexpr uint64_t TAG_OBJ_PTR      = 0x0002000000000000ULL; // 2 (binary 010) =>  Pointer
constexpr uint64_t TAG_VALUE_PTR    = 0x0003000000000000ULL; // 3 (binary 011) =>  Pointer to a Value - will be used in byte code
constexpr uint64_t TAG_STRING_ID    = 0x0004000000000000ULL; // 4 (binary 100) =>  StringTable uint32_t Identifier

constexpr uint64_t TAG_NATIVE_STRUCT= 0x0005000000000000ULL; // 5 (binary 101) => FFFF:Type, FFFFFFFF: ID from ??
constexpr uint64_t TAG_SF_ID        = 0x0006000000000000ULL; // 6 (binary 110) => for stateless lamda
constexpr uint64_t TAG_DUMMY_7      = 0x0007000000000000ULL; // 7 (binary 111)
// ----
constexpr uint64_t TAG_MASK         = 0x0007000000000000ULL; // for type safty - last type

constexpr uint64_t QNAN_AND_TAG_MASK = 0x7FFF000000000000ULL; // ==> QNAN_MASK | TAG_MASK


struct Unsafe { };

class Value {
private:
    uint64_t mBits; // 8 byte value

    explicit Value(uint64_t b) : mBits(b) {}

    std::string toStringSlowPath() const;

public:
    // Default constructor
    Value() : mBits(0) {}

    bool operator==(const Value& other) const { return mBits == other.mBits;}
    // -------------------------------------------------------------------------
    inline Value(Unsafe, uint64_t rawBits) noexcept : mBits(rawBits) {}
    // -------------------------------------------------------------------------
    Value(double d) {
        mBits = std::bit_cast<uint64_t>(d);
    }
    // -------------------------------------------------------------------------
    Value(bool b) {
        // NaN Mask + Int-Tag + 32-Bit Integers
        mBits = QNAN_MASK | TAG_INT | static_cast<uint32_t>(b);
    }
    // -------------------------------------------------------------------------
    Value(int32_t i) {
        // NaN Mask + Int-Tag + 32-Bit Integers
        mBits = QNAN_MASK | TAG_INT | static_cast<uint32_t>(i);
    }
    // -------------------------------------------------------------------------
    Value(uint8_t i) {
        mBits = QNAN_MASK | TAG_INT | static_cast<uint32_t>(i);
    }
    // -------------------------------------------------------------------------
    Value(uint32_t i) {
        // NaN Mask + Int-Tag + 32-Bit Integers
        mBits = QNAN_MASK | TAG_INT | i;
    }

    // -------------------------------------------------------------------------
    // cant save that completly :/
    Value(int64_t i) {
        mBits = QNAN_MASK | TAG_INT | static_cast<int64_t>(i);
    }
    // -------------------------------------------------------------------------
    Value(std::string str) {
        uint32_t strId = StringTable::insert(str);
        mBits = QNAN_MASK | TAG_STRING_ID | strId;
    }
    // -------------------------------------------------------------------------
    Value(ValueObject* obj) {
        uint64_t ptrBits = std::bit_cast<uint64_t>(obj);
        mBits = QNAN_MASK | TAG_OBJ_PTR | (ptrBits & 0x0000FFFFFFFFFFFFULL);
    }
    // -------------------------------------------------------------------------
    Value(Value* valuePtr) {
        uint64_t ptrBits = std::bit_cast<uint64_t>(valuePtr);
        mBits = QNAN_MASK | TAG_VALUE_PTR| (ptrBits & 0x0000FFFFFFFFFFFFULL);
    }
    // -------------------------------------------------------------------------
    // // Value(void* ptr) {
    // //     uint64_t ptrBits = std::bit_cast<uint64_t>(ptr);
    // //     mBits = QNAN_MASK | TAG_RAW_PTR| (ptrBits & 0x0000FFFFFFFFFFFFULL);
    // // }
    // -------------------------------------------------------------------------
    // overwrite for stateless lambas: TAG_SF_ID
    Value(U32 symId, uint64_t tagFlag) {
        mBits = QNAN_MASK | tagFlag | static_cast<uint32_t>(symId);
    }
    // -------------------------------------------------------------------------
    // TAG_NATIVE_STRUCT
    Value(uint16_t nativeTypeId, uint32_t instanceId) {
        uint64_t typePart = static_cast<uint64_t>(nativeTypeId) << 32;
        uint64_t idPart   = static_cast<uint64_t>(instanceId);
        mBits = QNAN_MASK | TAG_NATIVE_STRUCT | typePart | idPart;
    }


    // -------------------------------------------------------------------------
    // --- Typ-Check ---
    // -------------------------------------------------------------------------
    inline bool isDouble()  const { return (mBits & QNAN_MASK) != QNAN_MASK; }
    inline bool isInt()     const { return (mBits & QNAN_AND_TAG_MASK) == (QNAN_MASK | TAG_INT); }
    inline bool isObjectPointer() const { return (mBits & QNAN_AND_TAG_MASK) == (QNAN_MASK | TAG_OBJ_PTR); }
    inline bool isValuePointer() const { return (mBits & QNAN_AND_TAG_MASK) == (QNAN_MASK | TAG_VALUE_PTR); }
    // inline bool isRawPointer() const { return (mBits & QNAN_AND_TAG_MASK) == (QNAN_MASK | TAG_RAW_PTR); }
    inline bool isString() const { return (mBits & QNAN_AND_TAG_MASK) == (QNAN_MASK | TAG_STRING_ID); }
    inline bool isFunctionId() const { return (mBits & QNAN_AND_TAG_MASK) == (QNAN_MASK | TAG_SF_ID); }
    inline bool isAnyNativeStruct() const { return (mBits & QNAN_AND_TAG_MASK) == (QNAN_MASK | TAG_NATIVE_STRUCT); }
    inline bool isNativeStruct(uint16_t expectedTypeId) const {
        constexpr uint64_t TYPE_CHECK_MASK = 0xFFFFFFFF00000000ULL;
        uint64_t expectedHeader = QNAN_MASK
        | TAG_NATIVE_STRUCT
        | (static_cast<uint64_t>(expectedTypeId) << 32);
        return (mBits & TYPE_CHECK_MASK) == expectedHeader;
    }

    inline ValueType getType() const {
        if ((mBits & QNAN_MASK) != QNAN_MASK) {
            return ValueType::Double;
        }
        uint64_t tag = mBits & TAG_MASK;

        switch (tag) {
            case TAG_INT:           return ValueType::Int;
            case TAG_OBJ_PTR:       return ValueType::ObjectPointer;
            case TAG_VALUE_PTR:     return ValueType::ValuePointer;
            case TAG_STRING_ID:     return ValueType::StringId;
            case TAG_NATIVE_STRUCT: return ValueType::NativeStruct;
            default:
                return ValueType::NONE;
        }
    }


    // inline bool isString() const {
    //     return (isPointer() && asPointerObject()->mType == ValueObjectType::String);
    // }

    inline bool isNumber() const {ValueType t = getType(); return (t == ValueType::Int || t == ValueType::Double);}

    // -------------------------------------------------------------------------
    // --- Getter (Unboxing) ---
    // -------------------------------------------------------------------------
    inline double asFastDouble() const {
        return std::bit_cast<double>(mBits);
    }
    // -------------------------------------------------------------------------
    inline double asDouble() const {
        assert(isDouble());
        return std::bit_cast<double>(mBits);
    }
    // -------------------------------------------------------------------------
    inline int32_t asFastInt() const {
        return static_cast<int32_t>(mBits & 0xFFFFFFFFULL);
    }
    // -------------------------------------------------------------------------
    inline int32_t asInt() const {
        assert(isInt());
        return static_cast<int32_t>(mBits & 0xFFFFFFFFULL);
    }
    // -------------------------------------------------------------------------
    inline uint32_t asUInt() const {
        assert(isInt());
        return static_cast<uint32_t>(mBits & 0xFFFFFFFFULL);
    }
    // -------------------------------------------------------------------------
    inline uint32_t asString() const {
        assert(isString());
        return static_cast<uint32_t>(mBits & 0xFFFFFFFFULL);
    }
    // -------------------------------------------------------------------------
    //NOTE also used ObjectPointer!
    inline void* asPointer() const {
        assert(isObjectPointer());
        uint64_t ptrBits = mBits & 0x0000FFFFFFFFFFFFULL;
        return std::bit_cast<void*>(ptrBits);
    }

    // -------------------------------------------------------------------------
    inline ValueObject* asPointerObject() const {
        assert(isObjectPointer());
        uint64_t ptrBits = mBits & 0x0000FFFFFFFFFFFFULL;
        return std::bit_cast<ValueObject*>(ptrBits);
    }

    // inline void* asRawPointer() const {
    //     assert(isRawPointer());
    //     uint64_t ptrBits = mBits & 0x0000FFFFFFFFFFFFULL;
    //     return std::bit_cast<void*>(ptrBits);
    // }

    inline Value* asValuePointer() const {
        assert(isValuePointer());
        uint64_t ptrBits = mBits & 0x0000FFFFFFFFFFFFULL;
        return std::bit_cast<Value*>(ptrBits);
    }

    inline uint32_t asFunctionId() const {
        assert(isFunctionId());
        return asFastInt();
    }

    // -------------------------------------------------------------------------
    // native Struct
    inline uint16_t getNativeStructTypeId() const {
        return static_cast<uint16_t>((mBits >> 32) & 0xFFFF);
    }

    inline uint32_t getNativeStructInstanceId() const {
        return static_cast<uint32_t>(mBits & 0xFFFFFFFF);
    }
    inline uint64_t getNativeStruct() const {
        return static_cast<uint64_t>(mBits & 0x0000FFFFFFFFFFFFULL);
    }
    // -------------------------------------------------------------------------
    // --- Getter checking type (Unboxing) ---
    // -------------------------------------------------------------------------
    // -------------------------------------------------------------------------
    inline double getDouble() const {
        if (isDouble()) [[likely]] {
            return std::bit_cast<double>(mBits);
        }
        if (isInt())      return static_cast<double>(asFastInt());
        if (isString()) {
            const std::string& str = getStringRef();
            if (str.empty()) return std::numeric_limits<double>::quiet_NaN();

            char* endPtr = nullptr;
            double val = std::strtod(str.c_str(), &endPtr);

            if (endPtr == str.c_str()) {
                return std::numeric_limits<double>::quiet_NaN();
            }
            return val;
        }
        return std::numeric_limits<double>::quiet_NaN();
    }

    // -------------------------------------------------------------------------
    inline float getFloat() const {
        return static_cast<float>(getDouble());
    }

    // -------------------------------------------------------------------------
    inline int64_t getInt64() const {
        return static_cast<int64_t>(getInt());
    }
    inline int64_t getLong() const {
        return static_cast<int64_t>(getInt());
    }

    // -------------------------------------------------------------------------
    inline int32_t getInt() const {
        if (isInt()) [[likely]] {
            return asFastInt();
        }
        if (isDouble() || isString()) {
            double d = getDouble();
            // if (!std::isfinite(d)) { //TEST is safer but slower ?!
            //     return 0;
            // }
            return static_cast<int32_t>(static_cast<int64_t>(d));
        }
        return 0;
    }

    // -------------------------------------------------------------------------
    inline uint32_t getUInt() const {
        return static_cast<uint32_t>(getInt());
    }

    //
    inline int64_t getU64() const {
        return static_cast<uint64_t>(getInt());
    }
    // -------------------------------------------------------------------------
    inline uint32_t getU8() const {
        return static_cast<uint8_t>(getInt());
    }
    // -------------------------------------------------------------------------
    inline bool getBool() const {
        if (isInt()) [[likely]] {
            return (mBits & 0xFFFFFFFFULL) != 0;
        }
        if (isDouble())   return asFastDouble() != 0.0;
        if (isObjectPointer())  return asPointer() != nullptr;
        if (isString())   return !getStringRef().empty();
        // if (isRawPointer())  return asPointer() != nullptr;
        if (isFunctionId()) return true; // else it's not functionId
        return false;
    }

    // -------------------------------------------------------------------------
    inline void* getPointer() const {
        if (!isObjectPointer()) return nullptr;
        uint64_t ptrBits = mBits & 0x0000FFFFFFFFFFFFULL;
        return std::bit_cast<void*>(ptrBits);
    }

    // -------------------------------------------------------------------------
    // by reference
    inline const std::string& getStringRef() const {
        static const std::string empty = "";
        if (!isString()) return empty;
        return StringTable::get(asString());
    }
    inline const char * getStringChars() const {
        if (!isString()) return "";
        return StringTable::get(asString()).c_str();
    }


    inline const std::string getString() const {
        if (!isString()) return "";
        return StringTable::get(asString());
    }
    // -------------------------------------------------------------------------

    inline std::string toString() const {
        if (isString()) [[likely]] {
            return getStringRef();
        }
        return toStringSlowPath();
    }
    // -------------------------------------------------------------------------
    // Garbage Collection
    // -------------------------------------------------------------------------
    inline void Assign() const {
        if (isObjectPointer()) {
            if (auto* obj = asPointerObject()) obj->setAssigned(true);
            return;
        }
        // TODO include loop
        // else if (isAnyNativeStruct()) {
        //     NativeStructRegistry::retainValue(getNativeStruct());
        // }
    }

    inline void Release() const {
        if (isObjectPointer()) {
            if (auto* obj = asPointerObject()) obj->setAssigned(false);
            return;
        }
        // TODO include loop
        // else if (isAnyNativeStruct()) {
        //     NativeStructRegistry::releaseValue(getNativeStruct());
        // }
    }


    // -------------------------------------------------------------------------
    // Tools:
    // -------------------------------------------------------------------------
    void const print(bool appendLineFeed = false);
    // Debug getType
    std::string const getTypeName();
    static Value handleGenericAdd(const Value& a, const Value& b);
    static Value handleStringAdd(const Value& a, const Value& b);
};


    static constexpr std::string EmptyString("");
    static const Value EmptyStringValue = Value(EmptyString);
    static const Value NumberNullValue = Value(0);
    static const Value NaNValue = Value( std::numeric_limits<double>::quiet_NaN());

    // Trampolin
    inline Value gFieldUseGetSetSentinel = NaNValue;
    inline Value* const FIELD_USE_GET_SET = &gFieldUseGetSetSentinel;

} //namespace
