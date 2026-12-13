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

// NOTE moved to core/NativeStructRegistry.h
// // -----------------------------------------------------------------------------
// // Getter setter
// // -----------------------------------------------------------------------------
// struct StructFieldCallbacks {
//     using GetFn = std::function<bool(const Value& self, Value& outRet)>;
//     using SetFn = std::function<bool(const Value& self, const Value& newVal)>;
//
//     GetFn get;
//     SetFn set;
// };
//
// struct StructTypeInfo {
//     uint16_t typeId;
//     const char* name;
//     std::unordered_map<uint32_t, StructFieldCallbacks> fields;
// };

// // -----------------------------------------------------------------------------
// class NativeStructRegistry {
// public:
//     static uint16_t allocateTypeId(const char* typeName, IElfStorage* storage) {
//         static uint16_t nextTypeId = 1;
//         uint16_t id = nextTypeId++;
//
//         getStorages()[id] = storage;
//         registerTypeName(id, typeName);
//
//         std::string typeIdent = std::string("Type") + typeName;
//         FunctionMap::RegisterConstants(typeIdent, id);
//
//         return id;
//     }
//
//     static void registerStorage(uint16_t typeId, IElfStorage* storage) {
//         getStorages()[typeId] = storage;
//     }
//
//     static void registerField(uint16_t typeId, uint32_t symbolId, StructFieldCallbacks&& cb) {
//         auto& info = getTypeInfos()[typeId];
//         info.typeId = typeId;
//         info.fields[symbolId] = std::move(cb);
//     }
//
//     static void registerTypeName(uint16_t typeId, const char* name) {
//         auto& info = getTypeInfos()[typeId];
//         info.typeId = typeId;
//         info.name = name;
//     }
//
//     static const char* getTypeName(uint16_t typeId) {
//         auto& infos = getTypeInfos();
//         auto it = infos.find(typeId);
//         return (it != infos.end() && it->second.name) ? it->second.name : "UnknownStruct";
//     }
//
//
//     static const StructFieldCallbacks* findField(uint16_t typeId, uint32_t symbolId) {
//         auto& infos = getTypeInfos();
//         auto typeIt = infos.find(typeId);
//         if (typeIt == infos.end()) return nullptr;
//
//         auto& fields = typeIt->second.fields;
//         auto fieldIt = fields.find(symbolId);
//         return (fieldIt != fields.end()) ? &fieldIt->second : nullptr;
//     }
//
//     static void retainValue(uint64_t packedPayload) {
//         uint16_t typeId = static_cast<uint16_t>(packedPayload >> 32);
//         uint32_t id     = static_cast<uint32_t>(packedPayload);
//         if (auto* storage = findStorage(typeId)) storage->retain(id);
//     }
//
//     static void releaseValue(uint64_t packedPayload) {
//         uint16_t typeId = static_cast<uint16_t>(packedPayload >> 32);
//         uint32_t id     = static_cast<uint32_t>(packedPayload);
//         if (auto* storage = findStorage(typeId)) storage->release(id);
//     }
//
//     static void clearAll() {
//         for (auto& [typeId, storage] : getStorages()) {
//             if (storage) {
//                 storage->clear();
//             }
//         }
//     }
//
// private:
//     static IElfStorage* findStorage(uint16_t typeId) {
//         auto& map = getStorages();
//         auto it = map.find(typeId);
//         return (it != map.end()) ? it->second : nullptr;
//     }
//
//     static std::unordered_map<uint16_t, IElfStorage*>& getStorages() {
//         static std::unordered_map<uint16_t, IElfStorage*> storages;
//
//         // NOTE or on shutdown !
//         struct CleanupGuard {
//             ~CleanupGuard() { NativeStructRegistry::clearAll(); }
//         };
//         static CleanupGuard guard;
//         return storages;
//     }
//
//     static std::unordered_map<uint16_t, StructTypeInfo>& getTypeInfos() {
//         static std::unordered_map<uint16_t, StructTypeInfo> typeInfos;
//         return typeInfos;
//     }
// };

// -----------------------------------------------------------------------------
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

        StructFieldCallbacks cb;

        // LOAD FIELD
        cb.get = [member, typeId](const Value& self, Value& outRet) -> bool {
            if (!self.isNativeStruct(typeId)) return false;

            uint32_t id = static_cast<uint32_t>(self.getNativeStruct());
            StructT* ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().get(id);
            if (!ptr) return false;

            outRet = ValueConverter<CleanMember>::toValue(ptr->*member);
            return true;
        };

        // SAVE FIELD
        cb.set = [member, typeId](const Value& self, const Value& newVal) -> bool {
            if (!self.isNativeStruct(typeId)) return false;
            if (!ValueConverter<CleanMember>::check(newVal)) return false;

            uint32_t id = static_cast<uint32_t>(self.getNativeStruct());
            StructT* ptr = DreiZehn::NativeStructTraits<StructT>::getStorage().get(id);
            if (!ptr) return false;

            ptr->*member = ValueConverter<CleanMember>::fromValue(newVal);
            return true;
        };

        NativeStructRegistry::registerField(typeId, SymbolTable::insert(fieldName), std::move(cb));
        return *this;
    }
};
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
            if (!item) return Value(); // Null-Pointer wird zu NaNValue/Null
        }
        uint32_t id = NativeStructTraits<StorageT>::getStorage().add(item);
        return Value(NativeStructTraits<StorageT>::getTypeID(), id);
    }

    static T fromValue(const Value& v) {
        uint32_t id = static_cast<uint32_t>(v.getNativeStruct());
        StorageT* storedPtr = NativeStructTraits<StorageT>::getStorage().get(id);

        if constexpr (isDirectHandle) {
            // storedPtr ist vom Typ SDL_Window** -> einmal dereferenzieren gibt SDL_Window*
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
