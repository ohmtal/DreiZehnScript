//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Native Structs
// -----------------------------------------------------------------------------
#pragma once
#include <cinttypes>
#include <unordered_map>
#include <memory>
#include <functional>
#include <optional>

#include "templates/BaseTypeTraits.h"
#include "templates/ValueTypeTraits.h"
#include "core/Value.h"
#include "toolbox/SymbolTable.h"

#include "NativeStructStorage.h"
#include "NativeStructRegistry.h"
#include "core/VectorFunctions.h"


namespace DreiZehn {
    // ---
    // i added it for a slowpath test .. no difference
    void* resolveNativeStructPtrView(const uint32_t instanceId);
    // ---
    // common via Value
    // the findStorage is bad here - i'll try to speed up later!
    inline void* resolveNativeStructPtr(const Value& v) {
        uint16_t rawTypeId  = v.getNativeStructTypeId();
        uint32_t instanceId = v.getNativeStructInstanceId();

        if ((rawTypeId & StructViewTable::VIEW_FLAG) == 0) {
            auto* storage = NativeStructRegistry::findStorage(rawTypeId);
            return storage ? storage->getRawPtr(instanceId) : nullptr;
        } else {
            const StructViewEntry* view = StructViewTable::get(instanceId);
            if (!view) return nullptr;

            auto* parentStorage = NativeStructRegistry::findStorage(view->parentStorageTypeId);
            if (!parentStorage) return nullptr;

            void* basePtr = parentStorage->getRawPtr(view->parentInstanceId);
            return basePtr ? (static_cast<uint8_t*>(basePtr) + view->byteOffset) : nullptr;
        }
    }


template<typename T> struct MemberPointerTraits;
template<typename C, typename M>
struct MemberPointerTraits<M C::*> {
    using ClassType = C;
    using MemberType = M;
};


// -----------------------------------------------------------------------------
// Type Traits
// Also for non PoD Types:
// -----------------------------------------------------------------------------
template<typename T>
using CleanStructType = std::remove_cvref_t<std::remove_pointer_t<T>>;

template<typename T>
concept HasNativeStructTraits =
requires { NativeStructTraits<std::remove_cvref_t<T>>::getTypeID(); } ||
requires { NativeStructTraits<CleanStructType<T>>::getTypeID(); };


// --------------------------------------------
template<typename T>
requires HasNativeStructTraits<T>
struct ValueConverter<T> {
    static constexpr bool isDirectHandle = []() {
        using RawT = std::remove_cvref_t<T>;
        if constexpr (requires { { NativeStructTraits<RawT>::isHandle } -> std::convertible_to<bool>; }) {
            return NativeStructTraits<RawT>::isHandle;
        }
        return false;
    }();

    using StorageT = std::conditional_t<isDirectHandle, std::remove_cvref_t<T>, CleanStructType<T>>;
    // -------------------------------------------------------------------------
    static bool check(const Value& v) {
        return v.isNativeStruct(NativeStructTraits<StorageT>::getTypeID());
    }

    // -------------------------------------------------------------------------
    static Value toValue(const StorageT& item) {
        if constexpr (isDirectHandle) {
            if (!item) return NaNValue; // Null-Pointer to NaN
        }
        uint32_t id = NativeStructTraits<StorageT>::getStorage().add(item);
        return Value(NativeStructTraits<StorageT>::getTypeID(), id);
    }

    // -------------------------------------------------------------------------
    static T fromValue(const Value& v) {
        if constexpr (isDirectHandle) {
            uint32_t id = v.getNativeStructInstanceId();
            return NativeStructTraits<StorageT>::getStorage().get(id);
        } else {
            auto* ptr = static_cast<CleanStructType<T>*>(resolveNativeStructPtr(v));
            if constexpr (std::is_pointer_v<T>) {
                return ptr;
            } else {
                return ptr ? *ptr : StorageT{};
            }
        }
    }

    // static T fromValue(const Value& v) {
    //     uint32_t id = static_cast<uint32_t>(v.getNativeStruct());
    //     auto stored = NativeStructTraits<StorageT>::getStorage().get(id);
    //
    //     if constexpr (isDirectHandle) {
    //         return stored;
    //     } else if constexpr (std::is_pointer_v<T>) {
    //         return stored;
    //     } else {
    //         return stored ? *stored : StorageT{};
    //     }
    // }

    // static T fromValue(const Value& v) {
    //     uint32_t id = static_cast<uint32_t>(v.getNativeStruct());
    //     StorageT* storedPtr = NativeStructTraits<StorageT>::getStorage().get(id);
    //
    //     if constexpr (isDirectHandle) {
    //         return storedPtr ? *storedPtr : nullptr;
    //     } else if constexpr (std::is_pointer_v<T>) {
    //         return storedPtr;
    //     } else {
    //         return storedPtr ? *storedPtr : StorageT{};
    //     }
    // }

    // -------------------------------------------------------------------------
    static std::string getTypeName() {
        if constexpr (requires { NativeStructTraits<StorageT>::getTypeName(); }) {
            return std::string(NativeStructTraits<StorageT>::getTypeName());
        } else {
            // int id = NativeStructTraits<StorageT>::getTypeID();
            // auto it = gUserObjectTypes.find(id);
            // if (it != gUserObjectTypes.end()) return it->second.mName;
            return "NativeStruct";
        }
    }
    // -------------------------------------------------------------------------
    static bool clone(const Value& v, Value& result) {
        if constexpr (isDirectHandle) {
            return false;
        } else {
            uint32_t id = static_cast<uint32_t>(v.getNativeStruct());
            StorageT* storedPtr = NativeStructTraits<StorageT>::getStorage().get(id);

            if (!storedPtr) {
                return false;
            }

            result =  toValue(*storedPtr);
            return true;
        }
    }

};

namespace detail {
    struct StructRegistrarInternalTag {};
}
template<typename StructT, typename... FieldTs>
class StructRegistrar {
    template<typename, typename...> friend class StructRegistrar;

    std::string m_name;
    bool m_withConstructor;
    bool m_moved = false;
    std::tuple<FieldTs StructT::*...> m_members;

public:
    // ----------------------------------------------------
    explicit StructRegistrar(const char* name, bool withConstructor = true)
    : m_name(name), m_withConstructor(withConstructor), m_members()
    {
        uint16_t typeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
        DreiZehn::NativeStructRegistry::setTypeName(typeId, name);
    }

    // ----------------------------------------------------
    StructRegistrar(StructRegistrar&& other) noexcept
    : m_name(std::move(other.m_name)),
    m_withConstructor(other.m_withConstructor),
    m_members(std::move(other.m_members))
    {
        other.m_moved = true;
    }

    // ----------------------------------------------------
    template<typename MemberT>
    auto addField(const char* fieldName, MemberT StructT::* member) {
        using CleanMember = std::remove_cvref_t<MemberT>;
        uint16_t typeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();

        const StructT* dummy = nullptr;
        uint32_t byteOffset = static_cast<uint32_t>(
            reinterpret_cast<uintptr_t>(&(dummy->*member))
        );

        StructFieldCallbacks cb;
        cb.offset = byteOffset;

        // LOAD FIELD
        cb.get = [](const Value& self, uint32_t offset, Value& outRet) -> bool {
            const uint16_t expectedTypeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
            if (!self.isNativeStruct(expectedTypeId)) [[unlikely]] return false;

            constexpr bool isNestedStructView = []() {
                if constexpr (HasNativeStructTraits<CleanMember>) {
                    return !ValueConverter<CleanMember>::isDirectHandle;
                } else {
                    return false;
                }
            }();

            if constexpr (isNestedStructView) {
                uint16_t rawType = self.getNativeStructTypeId();
                uint32_t instId  = self.getNativeStructInstanceId();

                uint16_t parentStorageType = rawType;
                uint32_t parentInstanceId  = instId;
                uint32_t totalOffset       = offset;

                if (rawType & StructViewTable::VIEW_FLAG) {
                    const StructViewEntry* parentView = StructViewTable::get(instId);
                    if (!parentView) [[unlikely]] return false;
                    parentStorageType = parentView->parentStorageTypeId;
                    parentInstanceId  = parentView->parentInstanceId;
                    totalOffset      += parentView->byteOffset;
                }

                uint32_t viewId = StructViewTable::create(parentStorageType, parentInstanceId, totalOffset);
                uint16_t viewTypeId = DreiZehn::NativeStructTraits<CleanMember>::getTypeID() | StructViewTable::VIEW_FLAG;
                outRet = Value(viewTypeId, viewId);
                return true;
            } else {
                void* ptr = resolveNativeStructPtr(self);
                if (!ptr) [[unlikely]] return false;

                const auto* fieldPtr = reinterpret_cast<const CleanMember*>(
                    reinterpret_cast<const uint8_t*>(ptr) + offset
                );
                outRet = ValueConverter<CleanMember>::toValue(*fieldPtr);
                return true;
            }
        };

        // SAVE FIELD
        cb.set = [](const Value& self, uint32_t offset, const Value& newVal) -> bool {
            const uint16_t expectedTypeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
            if (!self.isNativeStruct(expectedTypeId)) [[unlikely]] return false;
            if (!ValueConverter<CleanMember>::check(newVal)) [[unlikely]] return false;
            void* ptr = resolveNativeStructPtr(self);
            if (!ptr) [[unlikely]] return false;

            auto* fieldPtr = reinterpret_cast<CleanMember*>(
                reinterpret_cast<uint8_t*>(ptr) + offset
            );
            *fieldPtr = ValueConverter<CleanMember>::fromValue(newVal);
            return true;
        };
        NativeStructRegistry::registerField(typeId, SymbolTable::insert(fieldName), fieldName, cb);

        m_moved = true;
        auto nextMembers = std::tuple_cat(m_members, std::make_tuple(member));

        return StructRegistrar<StructT, FieldTs..., MemberT>(
            std::move(m_name),
            m_withConstructor,
            std::move(nextMembers),
            detail::StructRegistrarInternalTag{}
        );
    }

    // ----------------------------------------------------
    ~StructRegistrar() {
        if (!m_moved && m_withConstructor) {
            constexpr bool canConstructWithFields =
            std::is_default_constructible_v<StructT> &&
            (sizeof...(FieldTs) > 0) &&
            (!std::is_array_v<FieldTs> && ...);

            if constexpr (canConstructWithFields) {
                registerWithFields(std::index_sequence_for<FieldTs...>{});
            } else if constexpr (std::is_default_constructible_v<StructT>) {
                RegisterAutoFunction(m_name, []() -> StructT { return StructT{}; });
            }
        }
    }

private:
    template<size_t... Is>
    void registerWithFields(std::index_sequence<Is...>) {
        auto membersCopy = m_members;
        RegisterAutoFunction(
            m_name,
            [membersCopy](FieldTs... args) -> StructT {
                StructT obj{};
                ((obj.*std::get<Is>(membersCopy) = args), ...);
                return obj;
            },
            std::make_tuple(FieldTs{}...)
        );
    }

    StructRegistrar(std::string&& name, bool withCtor, std::tuple<FieldTs StructT::*...>&& members, detail::StructRegistrarInternalTag)
    : m_name(std::move(name)), m_withConstructor(withCtor), m_members(std::move(members)) {}
};



// // // template<typename StructT>
// // // class StructRegistrar {
// // // public:
// // //     explicit StructRegistrar(const char* name) {
// // //         uint16_t typeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
// // //         DreiZehn::NativeStructRegistry::setTypeName(typeId, name);
// // //     }
// // //
// // //     template<typename MemberT>
// // //     StructRegistrar& addField(const char* fieldName, MemberT StructT::* member) {
// // //         using CleanMember = std::remove_cvref_t<MemberT>;
// // //         uint16_t typeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
// // //
// // //         const StructT* dummy = nullptr;
// // //         uint32_t byteOffset = static_cast<uint32_t>(
// // //             reinterpret_cast<uintptr_t>(&(dummy->*member))
// // //         );
// // //
// // //         StructFieldCallbacks cb;
// // //         cb.offset = byteOffset;
// // //
// // //         // LOAD FIELD
// // //         cb.get = [](const Value& self, uint32_t offset, Value& outRet) -> bool {
// // //             const uint16_t expectedTypeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
// // //             if (!self.isNativeStruct(expectedTypeId)) [[unlikely]] return false;
// // //
// // //             constexpr bool isNestedStructView = []() {
// // //                 if constexpr (HasNativeStructTraits<CleanMember>) {
// // //                     return !ValueConverter<CleanMember>::isDirectHandle;
// // //                 } else {
// // //                     return false;
// // //                 }
// // //             }();
// // //
// // //             if constexpr (isNestedStructView) {
// // //                 uint16_t rawType = self.getNativeStructTypeId();
// // //                 uint32_t instId  = self.getNativeStructInstanceId();
// // //
// // //                 uint16_t parentStorageType = rawType;
// // //                 uint32_t parentInstanceId  = instId;
// // //                 uint32_t totalOffset       = offset;
// // //
// // //                 if (rawType & StructViewTable::VIEW_FLAG) {
// // //                     const StructViewEntry* parentView = StructViewTable::get(instId);
// // //                     if (!parentView) [[unlikely]] return false;
// // //                     parentStorageType = parentView->parentStorageTypeId;
// // //                     parentInstanceId  = parentView->parentInstanceId;
// // //                     totalOffset      += parentView->byteOffset;
// // //                 }
// // //
// // //                 uint32_t viewId = StructViewTable::create(parentStorageType, parentInstanceId, totalOffset);
// // //                 uint16_t viewTypeId = DreiZehn::NativeStructTraits<CleanMember>::getTypeID() | StructViewTable::VIEW_FLAG;
// // //                 outRet = Value(viewTypeId, viewId);
// // //                 return true;
// // //             } else {
// // //                 // // // TEST ----> 400ms ! lol does not work anymore!
// // //                 // // uint32_t instId  = self.getNativeStructInstanceId();
// // //                 // // void* ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().getRawPtr(instId);
// // //                 // //
// // //                 // // // TEST PREV:
// // //                 void* ptr = resolveNativeStructPtr(self);
// // //                 if (!ptr) [[unlikely]] return false;
// // //
// // //                 const auto* fieldPtr = reinterpret_cast<const CleanMember*>(
// // //                     reinterpret_cast<const uint8_t*>(ptr) + offset
// // //                 );
// // //                 outRet = ValueConverter<CleanMember>::toValue(*fieldPtr);
// // //                 return true;
// // //             }
// // //         };
// // //
// // //         // SAVE FIELD
// // //         cb.set = [](const Value& self, uint32_t offset, const Value& newVal) -> bool {
// // //             const uint16_t expectedTypeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
// // //             if (!self.isNativeStruct(expectedTypeId)) [[unlikely]] return false;
// // //             if (!ValueConverter<CleanMember>::check(newVal)) [[unlikely]] return false;
// // //
// // //             // // // // TEST! ------> bringt NIX!!
// // //             // // // void* ptr;
// // //             // // // uint16_t rawTypeId  = self.getNativeStructTypeId();
// // //             // // // uint32_t instanceId = self.getNativeStructInstanceId();
// // //             // // // if ((rawTypeId & StructViewTable::VIEW_FLAG) == 0) {
// // //             // // //     ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().getRawPtr(instanceId);
// // //             // // // } else {
// // //             // // //     ptr = resolveNativeStructPtr(instanceId);
// // //             // // // }
// // //             // // // //TEST PREV: //
// // //             void* ptr = resolveNativeStructPtr(self);
// // //             if (!ptr) [[unlikely]] return false;
// // //
// // //             auto* fieldPtr = reinterpret_cast<CleanMember*>(
// // //                 reinterpret_cast<uint8_t*>(ptr) + offset
// // //             );
// // //             *fieldPtr = ValueConverter<CleanMember>::fromValue(newVal);
// // //             return true;
// // //         };
// // //
// // //         // NOTE: pre subfield
// // //         // cb.get = [](const Value& self, uint32_t offset, Value& outRet) -> bool {
// // //         //     const uint16_t expectedTypeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
// // //         //     if (!self.isNativeStruct(expectedTypeId)) [[unlikely]] return false;
// // //         //
// // //         //     uint32_t id = static_cast<uint32_t>(self.getNativeStruct());
// // //         //     StructT* ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().get(id);
// // //         //     if (!ptr) [[unlikely]] return false;
// // //         //
// // //         //     const auto* fieldPtr = reinterpret_cast<const CleanMember*>(
// // //         //         reinterpret_cast<const uint8_t*>(ptr) + offset
// // //         //     );
// // //         //     outRet = ValueConverter<CleanMember>::toValue(*fieldPtr);
// // //         //     return true;
// // //         // };
// // //         //
// // //         // // SAVE FIELD (Captureless Lambda -> pointer)
// // //         // cb.set = [](const Value& self, uint32_t offset, const Value& newVal) -> bool {
// // //         //     const uint16_t expectedTypeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
// // //         //     if (!self.isNativeStruct(expectedTypeId)) [[unlikely]] return false;
// // //         //     if (!ValueConverter<CleanMember>::check(newVal)) [[unlikely]] return false;
// // //         //
// // //         //     uint32_t id = static_cast<uint32_t>(self.getNativeStruct());
// // //         //     StructT* ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().get(id);
// // //         //     if (!ptr) [[unlikely]] return false;
// // //         //
// // //         //     auto* fieldPtr = reinterpret_cast<CleanMember*>(
// // //         //         reinterpret_cast<uint8_t*>(ptr) + offset
// // //         //     );
// // //         //     *fieldPtr = ValueConverter<CleanMember>::fromValue(newVal);
// // //         //     return true;
// // //         // };
// // //
// // //         NativeStructRegistry::registerField(typeId, SymbolTable::insert(fieldName), fieldName, cb);
// // //         return *this;
// // //     }
// // // };

// // -----------------------------------------------------------------------------
// // Type Traits
// // Also for non PoD Types:
// // -----------------------------------------------------------------------------
// template<typename T>
// using CleanStructType = std::remove_cvref_t<std::remove_pointer_t<T>>;
//
// template<typename T>
// concept HasNativeStructTraits =
// requires { NativeStructTraits<std::remove_cvref_t<T>>::getTypeID(); } ||
// requires { NativeStructTraits<CleanStructType<T>>::getTypeID(); };
//
// template<typename T>
// requires HasNativeStructTraits<T>
// struct ValueConverter<T> {
//     static constexpr bool isDirectHandle = []() {
//         using RawT = std::remove_cvref_t<T>;
//         if constexpr (requires { { NativeStructTraits<RawT>::isHandle } -> std::convertible_to<bool>; }) {
//             return NativeStructTraits<RawT>::isHandle;
//         }
//         return false;
//     }();
//
//     using StorageT = std::conditional_t<isDirectHandle, std::remove_cvref_t<T>, CleanStructType<T>>;
//     // -------------------------------------------------------------------------
//     static bool check(const Value& v) {
//         return v.isNativeStruct(NativeStructTraits<StorageT>::getTypeID());
//     }
//
//     // -------------------------------------------------------------------------
//     static Value toValue(const StorageT& item) {
//         if constexpr (isDirectHandle) {
//             if (!item) return NaNValue; // Null-Pointer to NaN
//         }
//         uint32_t id = NativeStructTraits<StorageT>::getStorage().add(item);
//         return Value(NativeStructTraits<StorageT>::getTypeID(), id);
//     }
//
//     // -------------------------------------------------------------------------
//     static T fromValue(const Value& v) {
//         if constexpr (isDirectHandle) {
//             uint32_t id = v.getNativeStructInstanceId();
//             return NativeStructTraits<StorageT>::getStorage().get(id);
//         } else {
//             auto* ptr = static_cast<CleanStructType<T>*>(resolveNativeStructPtr(v));
//             if constexpr (std::is_pointer_v<T>) {
//                 return ptr;
//             } else {
//                 return ptr ? *ptr : StorageT{};
//             }
//         }
//     }
//
//     // static T fromValue(const Value& v) {
//     //     uint32_t id = static_cast<uint32_t>(v.getNativeStruct());
//     //     auto stored = NativeStructTraits<StorageT>::getStorage().get(id);
//     //
//     //     if constexpr (isDirectHandle) {
//     //         return stored;
//     //     } else if constexpr (std::is_pointer_v<T>) {
//     //         return stored;
//     //     } else {
//     //         return stored ? *stored : StorageT{};
//     //     }
//     // }
//
//     // static T fromValue(const Value& v) {
//     //     uint32_t id = static_cast<uint32_t>(v.getNativeStruct());
//     //     StorageT* storedPtr = NativeStructTraits<StorageT>::getStorage().get(id);
//     //
//     //     if constexpr (isDirectHandle) {
//     //         return storedPtr ? *storedPtr : nullptr;
//     //     } else if constexpr (std::is_pointer_v<T>) {
//     //         return storedPtr;
//     //     } else {
//     //         return storedPtr ? *storedPtr : StorageT{};
//     //     }
//     // }
//
//     // -------------------------------------------------------------------------
//     static std::string getTypeName() {
//         if constexpr (requires { NativeStructTraits<StorageT>::getTypeName(); }) {
//             return std::string(NativeStructTraits<StorageT>::getTypeName());
//         } else {
//             // int id = NativeStructTraits<StorageT>::getTypeID();
//             // auto it = gUserObjectTypes.find(id);
//             // if (it != gUserObjectTypes.end()) return it->second.mName;
//             return "NativeStruct";
//         }
//     }
//     // -------------------------------------------------------------------------
//     static bool clone(const Value& v, Value& result) {
//         if constexpr (isDirectHandle) {
//             return false;
//         } else {
//             uint32_t id = static_cast<uint32_t>(v.getNativeStruct());
//             StorageT* storedPtr = NativeStructTraits<StorageT>::getStorage().get(id);
//
//             if (!storedPtr) {
//                 return false;
//             }
//
//             result =  toValue(*storedPtr);
//             return true;
//         }
//     }
//
// };

//------------------------------------------------------------------------------
// feed Vector Elements for pointer count function
template<typename T>
struct ValueConverter<std::vector<T>> {
    static std::string getTypeName() {
        return getScriptTypeName<T>() + "[]";
    }

    static bool check(const Value& v) {
        if (!v.isObjectPointer() || v.asPointerObject()->mType != TypeVectorObject) return false;
        VectorValueObject* vec = static_cast<VectorValueObject*>(v.asPointerObject());
        const auto& elements = vec->getElements();
        for (const auto& elem : elements) {
            if (!ValueConverter<T>::check(elem)) return false;
        }
        return true;
    }

    static std::vector<T> fromValue(const Value& v) {
        // checked before
        VectorValueObject* vec = static_cast<VectorValueObject*>(v.asPointerObject());
        const auto& elements = vec->getElements();
        std::vector<T> result;
        result.reserve(elements.size());
        for (const auto& elem : elements) {
            elem.Assign();
            result.push_back(ValueConverter<T>::fromValue(elem));
        }
        return result;
    }

    static Value toValue(const std::vector<T>& vec) {
        auto* arrayObj = new VectorValueObject();

        auto& elements = arrayObj->getElements();
        elements.reserve(vec.size());
        for (const auto& item : vec) {
            Value scriptVal = ValueConverter<T>::toValue(item);
            scriptVal.Assign();
            elements.push_back(std::move(scriptVal));
        }

        return ValueConverter<VectorValueObject*>::toValue(arrayObj);
    }

    // // static Value toValue(const std::vector<T>& vec) {
    // //     auto* arrayObj = new VectorValueObject();
    // //
    // //     auto& elements = arrayObj->getElements();
    // //     elements.reserve(vec.size());
    // //     for (const auto& item : vec) {
    // //         item.Assign();
    // //         elements.push_back(ValueConverter<T>::toValue(item));
    // //     }
    // //
    // //     return ValueConverter<VectorValueObject*>::toValue(arrayObj);
    // // }
};


// // ------------- OPTIONAL ----------------
// template<typename T>
// struct ValueConverter<std::optional<T>> {
//     static std::string getTypeName() {
//         if constexpr (requires { ValueConverter<T>::getTypeName(); }) {
//             return std::string(ValueConverter<T>::getTypeName());
//         } else {
//             return std::string(ValueConverter<T>::typeName);
//         }
//     }
//
//     static bool check(const Value& v) {
//         if (v == NaNValue) {
//             return true;
//         }
//         return ValueConverter<T>::check(v);
//     }
//
//     static std::optional<T> fromValue(const Value& v) {
//         if (v == NaNValue) {
//             return std::nullopt;
//         }
//         return ValueConverter<T>::fromValue(v);
//     }
//
//     static Value toValue(const std::optional<T>& val) {
//         if (!val.has_value()) {
//             return NaNValue;
//         }
//         return ValueConverter<T>::toValue(*val);
//     }
// };

// -----------------------------------------------------------------------------
// for types like SDL_Window with unload function
// -----------------------------------------------------------------------------
template<typename PtrT, void (*DestroyFn)(PtrT)>
void destroyHandleWrapper(PtrT& ptr) {
    if (ptr) {
        DestroyFn(ptr);
        ptr = nullptr;
    }
}

// -------------------------------------------------------------------------
// RegisterAutoConstructor
// -------------------------------------------------------------------------
template<typename T>
struct MemberFieldType;

template<typename ClassType, typename FieldType>
struct MemberFieldType<FieldType ClassType::*> {
    using type = FieldType;
};

template<typename T>
using MemberFieldType_t = typename MemberFieldType<T>::type;

template<typename StructType, auto... MemberPtrs>
inline void RegisterAutoConstructor(std::string_view name) {
    auto defaults = std::make_tuple(MemberFieldType_t<decltype(MemberPtrs)>{}...);
    RegisterAutoFunction(
        name,
        [](MemberFieldType_t<decltype(MemberPtrs)>... args) -> StructType {
            return StructType{ args... };
        },
        defaults
    );
}



} // namespace DreiZehn
// -----------------------------------------------------------------------------
// Macros:
// -----------------------------------------------------------------------------
// Called inside DreiZehn namespace

#define REGISTER_STRUCT(Type)                  StructRegistrar<Type>(#Type, false)
#define REGISTER_STRUCT_NAMED(Type, Name)      StructRegistrar<Type>(Name, false)

#define REGISTER_STRUCT_CTOR(Type)             StructRegistrar<Type>(#Type, true)
#define REGISTER_STRUCT_NAMED_CTOR(Type, Name) StructRegistrar<Type>(Name, true)


// Called outside DreiZehn namespace
#define REGISTER_DREIZEHN_STRUCT(Type)                  DreiZehn::StructRegistrar<Type>(#Type, false)
#define REGISTER_DREIZEHN_STRUCT_NAMED(Type, Name)      DreiZehn::StructRegistrar<Type>(Name, false)

#define REGISTER_DREIZEHN_STRUCT_CTOR(Type)             DreiZehn::StructRegistrar<Type>(#Type, true)
#define REGISTER_DREIZEHN_STRUCT_NAMED_CTOR(Type, Name) DreiZehn::StructRegistrar<Type>(Name, true)



// Called outside DreiZehn namespace
// PoD like SDL_FPoint
#define IMPLEMENT_DREIZEHN_STRUCT(type) \
template<> \
struct DreiZehn::NativeStructTraits<type> { \
    static uint16_t getTypeID() { \
        static uint16_t id = DreiZehn::NativeStructRegistry::allocateTypeId(#type, &getStorage()); \
        return id; \
    } \
    static DreiZehn::NativeStructStorage<type>& getStorage() { \
        static DreiZehn::NativeStructStorage<type> storage; \
        return storage; \
    } \
};

// Called inside DreiZehn namespace
#define IMPLEMENT_STRUCT(type) \
template<> \
struct NativeStructTraits<type> { \
    static uint16_t getTypeID() { \
        static uint16_t id = NativeStructRegistry::allocateTypeId(#type, &getStorage()); \
        return id; \
    } \
    static NativeStructStorage<type>& getStorage() { \
        static NativeStructStorage<type> storage; \
        return storage; \
    } \
};

// Called outside DreiZehn namespace
// Objects like SDL_Window Example:
// IMPLEMENT_HANDLE(SDL_Window*, SDL_DestroyWindow)
// NOTE: with Star!
#define IMPLEMENT_DREIZEHN_HANDLE(ptrType, destroyFn) \
template<> \
struct DreiZehn::NativeStructTraits<ptrType> { \
    static constexpr bool isHandle = true; \
    static uint16_t getTypeID() { \
        static uint16_t id = DreiZehn::NativeStructRegistry::allocateTypeId(#ptrType, &getStorage()); \
        return id; \
    } \
    static DreiZehn::NativeStructStorage<ptrType, &DreiZehn::destroyHandleWrapper<ptrType, destroyFn>>& getStorage() { \
        static DreiZehn::NativeStructStorage<ptrType, &DreiZehn::destroyHandleWrapper<ptrType, destroyFn>> storage; \
        return storage; \
    } \
};

// Called inside DreiZehn namespace
#define IMPLEMENT_HANDLE(ptrType, destroyFn) \
template<> \
struct NativeStructTraits<ptrType> { \
    static constexpr bool isHandle = true; \
    static uint16_t getTypeID() { \
        static uint16_t id = NativeStructRegistry::allocateTypeId(#ptrType, &getStorage()); \
        return id; \
    } \
    static NativeStructStorage<ptrType, &destroyHandleWrapper<ptrType, destroyFn>>& getStorage() { \
        static NativeStructStorage<ptrType, &destroyHandleWrapper<ptrType, destroyFn>> storage; \
        return storage; \
    } \
};


// -----------------------------------------------------------------------------
// DOCU :
// -----------------------------------------------------------------------------

//NOTE  Example:
// IMPLEMENT_STRUCT(FooVec
//
// StructRegistrar<FooVec>("FooVec")
// .addField("x", &FooVec::x)
// .addField("y", &FooVec::y)
// .addField("z", &FooVec::z);
// }
// with macro:
// REGISTER_STRUCT(FooVec)
// .addField("x", &FooVec::x)
// .addField("y", &FooVec::y);

// -----------------------------------------------------------------------------
// type with pointer and count as lambda
// -----------------------------------------------------------------------------

// NOTE Example: SDL_GetRectEnclosingPoints
// RegisterAutoFunction("SDL_GetRectEnclosingPoints",
//     [](const std::vector<SDL_FPoint>& points, const SDL_FRect* clip) -> std::optional<SDL_FRect>
// {
//         SDL_FRect result{};
//         if (SDL_GetRectEnclosingPointsFloat(points.data(), (int)points.size(), clip, &result)) {
//             return result;
//         }
//         return std::nullopt;
//     },
//     std::make_tuple(static_cast<const SDL_FRect*>(nullptr))
// );
// -----------------------------------------------------------------------------
// non PoD Type (HANDLE)
// -----------------------------------------------------------------------------

// IMPLEMENT_HANDLE(SDL_Window*, SDL_DestroyWindow)
// IMPLEMENT_HANDLE(SDL_Renderer*, SDL_DestroyRenderer)
//
// DEFINE_NS_FUNCTION(SDL, CreateWindow, SDL_Window*, (const char* title, int w, int h, Uint32 flags), (0), "") {
//     return SDL_CreateWindow(title, w, h, flags);
// }
//
// DEFINE_NS_FUNCTION(SDL, DestroyWindow, bool, (Value winVal), (), "") {
//     if (!winVal.isNativeStruct(DreiZehn::NativeStructTraits<SDL_Window*>::getTypeID())) {
//         return false;
//     }
//     uint32_t id = static_cast<uint32_t>(winVal.getNativeStruct());
//     return DreiZehn::NativeStructTraits<SDL_Window*>::getStorage().remove(id);
// }

// -----------------------------------------------------------------------------
// native struct test
// -----------------------------------------------------------------------------
// /*
//  *    p = Point::new(1,2);Point::dump(p); print Point::setbyname(p,"x",7);Point::dump(p);
//  */
// // -----------------------------------------------------------------------------
// #include "templates/NativeStructs.h"
//
// static bool testInitDone = false;
// IMPLEMENT_STRUCT(::SDL_FPoint)
//
// void initStructs() {
//     if (testInitDone) return;
//     testInitDone = true;
//     REGISTER_STRUCT(SDL_FPoint)
//     .addField("x", &::SDL_FPoint::x)
//     .addField("y", &::SDL_FPoint::y);
// }
//
//
//
// Value getPointFieldValue(const Value& struct_value, std::string fieldName) {
//     U32 symId = SymbolTable::insert(fieldName);
//     Value result = NaNValue;
//     if (struct_value.isAnyNativeStruct()) {
//         uint16_t typeId = struct_value.getNativeStructTypeId();
//         const auto* fieldCb = DreiZehn::NativeStructRegistry::findField(typeId, symId);
//         if (!fieldCb || !fieldCb->get(struct_value, result)) {
//             Tools::errorf("Load Struct Field::Unknown Field: %s in struct: %s\n", SymbolTable::getName(symId).c_str(),
//                           NativeStructRegistry::getTypeName(typeId));
//         }
//     } else {
//         Tools::errorf("Value is not a Struct! %s", struct_value.toString().c_str());
//     }
//     return result;
// }
// Value setPointFieldValue(const Value& struct_value, std::string fieldName, const Value& value) {
//     U32 symId = SymbolTable::insert(fieldName);
//     Value result = NaNValue;
//     if (struct_value.isAnyNativeStruct()) {
//         uint16_t typeId = struct_value.getNativeStructTypeId();
//         const auto* fieldCb = DreiZehn::NativeStructRegistry::findField(typeId, symId);
//
//         if (!fieldCb || !fieldCb->set(struct_value, value)) {
//             Tools::errorf("Save Struct Field::Unknown Field: %s in struct: %s\n", SymbolTable::getName(symId).c_str(),
//                           NativeStructRegistry::getTypeName(typeId));
//             return result;
//         }
//         result = value;
//     } else {
//         Tools::errorf("Value is not a Struct! %s", struct_value.toString().c_str());
//     }
//     return result;
// }
//
// DEFINE_NS_FUNCTION(Point,new,SDL_FPoint,(float x ,float y),(0.f,0.f),"construct a float point and return the value") {
//     initStructs();
//     SDL_FPoint p{ x, y };
//     return p;
// }
//
// // DEFINE_NS_FUNCTION(Point,new,Value,(float x ,float y),(0.f,0.f),"construct a float point and return the value") {
// //     SDL_FPoint p{ x, y };
// //     return DreiZehn::ValueConverter<SDL_FPoint>::toValue(p);
// // }
//
// DEFINE_NS_FUNCTION(Point,setbyname,Value,(Value v, const char* fieldname, float f),(),"TEST set a field by string and value") {
//     return setPointFieldValue(v,fieldname,Value(f));
// }
//
// DEFINE_NS_FUNCTION(Point,dump,void,(SDL_FPoint p),(),"dump values of a  Point") {
//     Tools::printf("%.2f %.2f", p.x, p.y);
// }
//
// // DEFINE_NS_FUNCTION(Point,get,void,(SDL_FPoint p, float x ,float y),(0.f,0.f),"set x,y in a float Point") {
// //     p.x = x;
// //     p.y = y;
// // }
//
