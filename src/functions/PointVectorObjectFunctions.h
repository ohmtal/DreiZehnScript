//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Point Vector Objects: Vector3,
//-----------------------------------------------------------------------------
#pragma once

#include <vector>
#include "core/Value.h"
#include "core/ValueObject.h"
#include "core/VectorFunctions.h"

#include "core/engineApi.h"

namespace DreiZehn {

    struct Vector2 {
        double x = 0.0;
        double y = 0.0;
    };

    struct Vector3 {
        double x = 0.0;
        double y = 0.0;
        double z = 0.0;
    };

    struct Point3F {
        float x = 0.0;
        float y = 0.0;
        float z = 0.0;
    };

    IMPLEMENT_STRUCT(Point3F);
    inline void Point3FUnload(Point3F* ptr) { if (ptr) delete(ptr);}
    IMPLEMENT_HANDLE(Point3F*, Point3FUnload);

    struct Vector4 {
        double x = 0.0;
        double y = 0.0;
        double z = 0.0;
        double w = 0.0;
    };

    // -------------------------------------------------------------------------
    // Vector2Object
    // -------------------------------------------------------------------------
    inline const int TypeVector2Object =  RegisterUserObjectType("Vector2");
    struct Vector2Object : public ValueObject {
        Vector2 mVec = {0};
        Vector2Object() : ValueObject(TypeVector2Object) { mSupportClone = true;}
        ~Vector2Object() = default;

        ValueObject* clone() override;
        static Vector2Object* Construct(TypedRangeArray<Value, 0,3> args);
        static void RegisterSymbols();
        std::string toString() override;
        Vector2Object* setRanged(TypedRangeArray<Value,1,3> args);
        Vector2Object* set( ValueSpanConst args);
    };
    IMPLEMENT_CLASS(Vector2Object, TypeVector2Object);

    // -------------------------------------------------------------------------
    // Vector3Object
    // -------------------------------------------------------------------------
    inline const int TypeVector3Object =  RegisterUserObjectType("Vector3");
    struct Vector3Object : public ValueObject {
        Vector3 mVec = {0};
        Vector3Object() : ValueObject(TypeVector3Object) { mSupportClone = true;}
        ~Vector3Object() = default;

        ValueObject* clone() override;
        static Vector3Object* Construct(TypedRangeArray<Value, 0,3> args);
        static void RegisterSymbols();
        std::string toString() override;
        Vector3Object* setRanged(TypedRangeArray<Value,1,3> args);
        Vector3Object* set( ValueSpanConst args);
    };
    IMPLEMENT_CLASS(Vector3Object, TypeVector3Object);
    // -------------------------------------------------------------------------
    // Vector4Object
    // -------------------------------------------------------------------------
    inline const int TypeVector4Object =  RegisterUserObjectType("Vector4");
    struct Vector4Object : public ValueObject {
        Vector4 mVec = {0};
        Vector4Object() : ValueObject(TypeVector4Object) { mSupportClone = true;}
        ~Vector4Object() = default;

        ValueObject* clone() override;
        static Vector4Object* Construct(TypedRangeArray<Value, 0,3> args);
        static void RegisterSymbols();
        std::string toString() override;
        Vector4Object* setRanged(TypedRangeArray<Value,1,3> args);
        Vector4Object* set( ValueSpanConst args);
    };
    IMPLEMENT_CLASS(Vector4Object, TypeVector4Object);

    // -------------------------------------------------------------------------
    // -------------------------------------------------------------------------
    void RegisterPointVectorObjectFunctions(Environment& env);

}
