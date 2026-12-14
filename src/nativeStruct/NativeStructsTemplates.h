//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// -----------------------------------------------------------------------------
// TODO when adding to VM/AST add it's own mark and sweep:
//  ++  `} else if (post.isAnyNativeStruct()) { NativeStructRegistry::retainValue(post.getNativeStruct()); }`
//  --  `else if (pre.isAnyNativeStruct()) { NativeStructRegistry::releaseValue(pre.getNativeStruct()); }`
// -----------------------------------------------------------------------------
#pragma once
#include <cinttypes>
#include <unordered_map>
#include <functional>
#include "templates/BaseTypeTraits.h"
#include "templates/ValueTypeTraits.h"
#include "core/Value.h"
#include "toolbox/ElfStorage.h"
#include "toolbox/SymbolTable.h"
#include "NativeStructRegistry.h"
#include "core/VectorFunctions.h"


namespace DreiZehn {

    template<typename T> struct MemberPointerTraits;
    template<typename C, typename M>
    struct MemberPointerTraits<M C::*> {
        using ClassType = C;
        using MemberType = M;
    };

    // // // template<typename StructT>
    // // // class StructRegistrar {
    // // // public:
    // // //     explicit StructRegistrar(const char* name) {
    // // //         uint16_t typeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
    // // //         DreiZehn::NativeStructRegistry::setTypeName(typeId, name);
    // // //     }
    // // //
    // // //     template<auto MemberPtr>
    // // //     StructRegistrar& addField(const char* fieldName) {
    // // //         using MemberT = typename MemberPointerTraits<decltype(MemberPtr)>::MemberType;
    // // //         using CleanMember = std::remove_cvref_t<MemberT>;
    // // //         uint16_t typeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
    // // //
    // // //         StructFieldCallbacks cb;
    // // //
    // // //         // LOAD FIELD (Captureless Lambda -> as pointer)
    // // //         cb.get = [](const Value& self, Value& outRet) -> bool {
    // // //             const uint16_t expectedTypeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
    // // //             if (!self.isNativeStruct(expectedTypeId)) [[unlikely]] return false;
    // // //
    // // //             uint32_t id = static_cast<uint32_t>(self.getNativeStruct());
    // // //             StructT* ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().get(id);
    // // //             if (!ptr) [[unlikely]] return false;
    // // //
    // // //             outRet = ValueConverter<CleanMember>::toValue(ptr->*MemberPtr);
    // // //             return true;
    // // //         };
    // // //
    // // //         // SAVE FIELD (Captureless Lambda -> as pointer)
    // // //         cb.set = [](const Value& self, const Value& newVal) -> bool {
    // // //             const uint16_t expectedTypeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
    // // //             if (!self.isNativeStruct(expectedTypeId)) [[unlikely]] return false;
    // // //             if (!ValueConverter<CleanMember>::check(newVal)) [[unlikely]] return false;
    // // //
    // // //             uint32_t id = static_cast<uint32_t>(self.getNativeStruct());
    // // //             StructT* ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().get(id);
    // // //             if (!ptr) [[unlikely]] return false;
    // // //
    // // //             ptr->*MemberPtr = ValueConverter<CleanMember>::fromValue(newVal);
    // // //             return true;
    // // //         };
    // // //
    // // //         NativeStructRegistry::registerField(typeId, SymbolTable::insert(fieldName), fieldName, cb);
    // // //         return *this;
    // // //     }
    // // // };

    template<typename StructT>
    class StructRegistrar {
    public:
        explicit StructRegistrar(const char* name) {
            uint16_t typeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
            DreiZehn::NativeStructRegistry::setTypeName(typeId, name);
        }

        template<typename MemberT>
        StructRegistrar& addField(const char* fieldName, MemberT StructT::* member) {
            using CleanMember = std::remove_cvref_t<MemberT>;
            uint16_t typeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();

            const StructT* dummy = nullptr;
            uint32_t byteOffset = static_cast<uint32_t>(
                reinterpret_cast<uintptr_t>(&(dummy->*member))
            );

            StructFieldCallbacks cb;
            cb.offset = byteOffset;

            // LOAD FIELD (Captureless Lambda -> pointer!)
            cb.get = [](const Value& self, uint32_t offset, Value& outRet) -> bool {
                const uint16_t expectedTypeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
                if (!self.isNativeStruct(expectedTypeId)) [[unlikely]] return false;

                uint32_t id = static_cast<uint32_t>(self.getNativeStruct());
                StructT* ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().get(id);
                if (!ptr) [[unlikely]] return false;

                const auto* fieldPtr = reinterpret_cast<const CleanMember*>(
                    reinterpret_cast<const uint8_t*>(ptr) + offset
                );
                outRet = ValueConverter<CleanMember>::toValue(*fieldPtr);
                return true;
            };

            // SAVE FIELD (Captureless Lambda -> pointer)
            cb.set = [](const Value& self, uint32_t offset, const Value& newVal) -> bool {
                const uint16_t expectedTypeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
                if (!self.isNativeStruct(expectedTypeId)) [[unlikely]] return false;
                if (!ValueConverter<CleanMember>::check(newVal)) [[unlikely]] return false;

                uint32_t id = static_cast<uint32_t>(self.getNativeStruct());
                StructT* ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().get(id);
                if (!ptr) [[unlikely]] return false;

                auto* fieldPtr = reinterpret_cast<CleanMember*>(
                    reinterpret_cast<uint8_t*>(ptr) + offset
                );
                *fieldPtr = ValueConverter<CleanMember>::fromValue(newVal);
                return true;
            };

            NativeStructRegistry::registerField(typeId, SymbolTable::insert(fieldName), fieldName, cb);
            return *this;
        }
    };


// -----------------------------------------------------------------------------
// // template<typename StructT>
// // class StructRegistrar {
// // public:
// //     explicit StructRegistrar(const char* name) {
// //         uint16_t typeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
// //         DreiZehn::NativeStructRegistry::setTypeName(typeId, name);
// //     }
// //     template<typename MemberT>
// //     StructRegistrar& addField(const char* fieldName, MemberT StructT::* member) {
// //         using CleanMember = std::remove_cvref_t<MemberT>;
// //         uint16_t typeId = DreiZehn::NativeStructTraits<StructT>::getTypeID();
// //
// //         StructFieldCallbacks cb;
// //
// //         // LOAD FIELD
// //         cb.get = [member, typeId](const Value& self, Value& outRet) -> bool {
// //             if (!self.isNativeStruct(typeId)) return false;
// //
// //             uint32_t id = static_cast<uint32_t>(self.getNativeStruct());
// //             StructT* ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().get(id);
// //             if (!ptr) return false;
// //
// //             outRet = ValueConverter<CleanMember>::toValue(ptr->*member);
// //             return true;
// //         };
// //
// //         // SAVE FIELD
// //         cb.set = [member, typeId](const Value& self, const Value& newVal) -> bool {
// //             if (!self.isNativeStruct(typeId)) return false;
// //             if (!ValueConverter<CleanMember>::check(newVal)) return false;
// //
// //             uint32_t id = static_cast<uint32_t>(self.getNativeStruct());
// //             StructT* ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().get(id);
// //             if (!ptr) return false;
// //
// //             ptr->*member = ValueConverter<CleanMember>::fromValue(newVal);
// //             return true;
// //         };
// //
// //         NativeStructRegistry::registerField(typeId, SymbolTable::insert(fieldName),fieldName, std::move(cb));
// //         return *this;
// //     }
// // };
// -----------------------------------------------------------------------------
// Type Traits
// Also for non PoD Types:
// -----------------------------------------------------------------------------
template<typename T>
using CleanStructType = std::remove_cvref_t<std::remove_pointer_t<T>>;

template<typename T>
struct ValueConverter<T, std::void_t<decltype(NativeStructTraits<CleanStructType<T>>::getTypeID())>> {
    static constexpr bool isDirectHandle = []() {
        if constexpr (requires { { NativeStructTraits<T>::isHandle } -> std::convertible_to<bool>; }) {
            return NativeStructTraits<T>::isHandle;
        }
        return false;
    }();

    using StorageT = std::conditional_t<isDirectHandle, T, CleanStructType<T>>;

    static bool check(const Value& v) {
        return v.isNativeStruct(NativeStructTraits<StorageT>::getTypeID());
    }

    static Value toValue(const StorageT& item) {
        if constexpr (isDirectHandle) {
            if (!item) return NaNValue; // Null-Pointer to NaN
        }
        uint32_t id = NativeStructTraits<StorageT>::getStorage().add(item);
        return Value(NativeStructTraits<StorageT>::getTypeID(), id);
    }

    static T fromValue(const Value& v) {
        uint32_t id = static_cast<uint32_t>(v.getNativeStruct());
        StorageT* storedPtr = NativeStructTraits<StorageT>::getStorage().get(id);

        if constexpr (isDirectHandle) {
            return storedPtr ? *storedPtr : nullptr;
        } else if constexpr (std::is_pointer_v<T>) {
            //  Struct-Pointer like SDL_FPoint*
            return storedPtr;
        } else {
            //  Struct-Values like SDL_FPoint
            return storedPtr ? *storedPtr : StorageT{};
        }
    }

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
};

//------------------------------------------------------------------------------
// feed Vector Elements for pointer count function
template<typename T>
struct ValueConverter<std::vector<T>> {
    static std::string getTypeName() {
        return getScriptTypeName<T>() + "[]"; // Ergibt z.B. "SDL_FPoint[]" in der Hilfe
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
            item.Assign();
            elements.push_back(ValueConverter<T>::toValue(item));
        }

        return ValueConverter<VectorValueObject*>::toValue(arrayObj);
    }
};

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
// for types like SDL_Window with unload function
// -----------------------------------------------------------------------------
template<typename PtrT, void (*DestroyFn)(PtrT)>
void destroyHandleWrapper(PtrT& ptr) {
    if (ptr) {
        DestroyFn(ptr);
        ptr = nullptr;
    }
}

} // namespace DreiZehn
// -----------------------------------------------------------------------------
// Macros:
// -----------------------------------------------------------------------------
// Called inside DreiZehn namespace
#define REGISTER_STRUCT(type) StructRegistrar<type>(#type)
#define REGISTER_STRUCT_NAMED(type,name) StructRegistrar<type>(#name)

// Called outside DreiZehn namespace
#define REGISTER_DREIZEHN_STRUCT(type) DreiZehn::StructRegistrar<type>(#type)
#define REGISTER_DREIZEHN_STRUCT_NAMED(type,name) DreiZehn::StructRegistrar<type>(#name)


// Called outside DreiZehn namespace
// PoD like SDL_FPoint
#define IMPLEMENT_DREIZEHN_STRUCT(type) \
template<> \
struct DreiZehn::NativeStructTraits<type> { \
    static uint16_t getTypeID() { \
        static uint16_t id = DreiZehn::NativeStructRegistry::allocateTypeId(#type, &getStorage()); \
        return id; \
    } \
    static DreiZehn::ElfStorage<type>& getStorage() { \
        static DreiZehn::ElfStorage<type> storage; \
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
    static ElfStorage<type>& getStorage() { \
        static ElfStorage<type> storage; \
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
    static DreiZehn::ElfStorage<ptrType, &DreiZehn::destroyHandleWrapper<ptrType, destroyFn>>& getStorage() { \
        static DreiZehn::ElfStorage<ptrType, &DreiZehn::destroyHandleWrapper<ptrType, destroyFn>> storage; \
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
    static ElfStorage<ptrType, &destroyHandleWrapper<ptrType, destroyFn>>& getStorage() { \
        static ElfStorage<ptrType, &destroyHandleWrapper<ptrType, destroyFn>> storage; \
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
