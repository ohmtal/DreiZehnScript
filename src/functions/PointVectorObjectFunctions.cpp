//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Point Vector Objects: Vector3,
//-----------------------------------------------------------------------------
#include "PointVectorObjectFunctions.h"

namespace DreiZehn {

    // -------------------------------------------------------------------------
    // Vector2Object
    // -------------------------------------------------------------------------
    ValueObject* Vector2Object::clone()  {
        Vector2Object* clone = new Vector2Object();
        ValueObject::cloneBase(clone);
        clone->mVec = this->mVec;
        return clone;
    }


    Vector2Object* Vector2Object::Construct(TypedRangeArray<Value, 0,3> args) {
        Vector2Object* v = new Vector2Object();
        if (!args.empty()) v->set(args.toSpanConst());
        return v;
    }

    // -------------------------------------------------------------------------
    void Vector2Object::RegisterSymbols() {
        static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;

        RegisterAutoFunction("Vector2::new",&Vector2Object::Construct,{},"Return a new Vector2 (3D floating point) Object. Optional x,y,z");

        RegisterAutoField(TypeVector2Object, "x", &Vector2Object::mVec, &Vector2::x);
        RegisterAutoField(TypeVector2Object, "y", &Vector2Object::mVec, &Vector2::y);

        RegisterAutoMethod(TypeVector2Object, "set", &Vector2Object::setRanged,{}, "Set by Vector2, Vector or single values");


    }
    // -------------------------------------------------------------------------
    std::string Vector2Object::toString() {
        char buffer[64];
        snprintf(buffer, sizeof(buffer), "%f %f", mVec.x, mVec.y);
        return std::string(buffer);
    }
    // -------------------------------------------------------------------------
    Vector2Object* Vector2Object::setRanged(TypedRangeArray<Value,1,3> args) {
        return set(args);
    }
    Vector2Object* Vector2Object::set( ValueSpanConst args) {
        if (args.size() == 1 && args[0].isObjectPointer()){
            ValueObject* obj = args[0].asPointerObject();
            if (obj->mType == TypeVector2Object) [[likely]] {
                mVec = static_cast<Vector2Object*>(obj)->mVec;
                return this;
            } else if (obj->mType == TypeVectorObject) {
                VectorValueObject* vec = static_cast<VectorValueObject*>(obj);
                const  ValueVector& elements = vec->getElements();
                size_t vecSize = elements.size();
                if (vecSize > 0 ) mVec.x = elements[0].getDouble();
                if (vecSize > 1 ) mVec.y = elements[1].getDouble();
                return this;
            }
            return nullptr;
        }

        if (args.size() > 0 ) mVec.x = args[0].getDouble();
        if (args.size() > 1 ) mVec.y = args[1].getDouble();
        return this;
    }


    // -------------------------------------------------------------------------
    // Vector3Object
    // -------------------------------------------------------------------------
    ValueObject* Vector3Object::clone()  {
        Vector3Object* clone = new Vector3Object();
        ValueObject::cloneBase(clone);
        clone->mVec = this->mVec;
        return clone;
    }


    Vector3Object* Vector3Object::Construct(TypedRangeArray<Value, 0,3> args) {
        Vector3Object* v = new Vector3Object();
        if (!args.empty()) v->set(args.toSpanConst());
        return v;
    }

    // -------------------------------------------------------------------------
    void Vector3Object::RegisterSymbols() {
        static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;

        RegisterAutoFunction("Vector3::new",&Vector3Object::Construct,{},"Return a new Vector3 (3D floating point) Object. Optional x,y,z");

        RegisterAutoField(TypeVector3Object, "x", &Vector3Object::mVec, &Vector3::x);
        RegisterAutoField(TypeVector3Object, "y", &Vector3Object::mVec, &Vector3::y);
        RegisterAutoField(TypeVector3Object, "z", &Vector3Object::mVec, &Vector3::z);

        RegisterAutoMethod(TypeVector3Object, "set", &Vector3Object::setRanged,{}, "Set by Vector3, Vector or single values");


    }
    // -------------------------------------------------------------------------
    std::string Vector3Object::toString() {
        char buffer[64];
        snprintf(buffer, sizeof(buffer), "%f %f %f", mVec.x, mVec.y, mVec.z);
        return std::string(buffer);
    }
    // -------------------------------------------------------------------------
    Vector3Object* Vector3Object::setRanged(TypedRangeArray<Value,1,3> args) {
        return set(args);
    }
    Vector3Object* Vector3Object::set( ValueSpanConst args) {
        if (args.size() == 1 && args[0].isObjectPointer()){
            ValueObject* obj = args[0].asPointerObject();
            if (obj->mType == TypeVector3Object) [[likely]] {
                mVec = static_cast<Vector3Object*>(obj)->mVec;
                return this;
            } else if (obj->mType == TypeVectorObject) {
                VectorValueObject* vec = static_cast<VectorValueObject*>(obj);
                const  ValueVector& elements = vec->getElements();
                size_t vecSize = elements.size();
                if (vecSize > 0 ) mVec.x = elements[0].getDouble();
                if (vecSize > 1 ) mVec.y = elements[1].getDouble();
                if (vecSize > 2 ) mVec.z = elements[2].getDouble();
                return this;
            }
            return nullptr;
        }

        if (args.size() > 0 ) mVec.x = args[0].getDouble();
        if (args.size() > 1 ) mVec.y = args[1].getDouble();
        if (args.size() > 2 ) mVec.z = args[2].getDouble();
        return this;
    }
    // -------------------------------------------------------------------------
    // Vector4Object
    // -------------------------------------------------------------------------
    ValueObject* Vector4Object::clone()  {
        Vector4Object* clone = new Vector4Object();
        ValueObject::cloneBase(clone);
        clone->mVec = this->mVec;
        return clone;
    }


    Vector4Object* Vector4Object::Construct(TypedRangeArray<Value, 0,3> args) {
        Vector4Object* v = new Vector4Object();
        if (!args.empty()) v->set(args.toSpanConst());
        return v;
    }

    // -------------------------------------------------------------------------
    void Vector4Object::RegisterSymbols() {
        static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;

        RegisterAutoFunction("Vector4::new",&Vector4Object::Construct,{},"Return a new Vector4 (3D floating point) Object. Optional x,y,z");

        RegisterAutoField(TypeVector4Object, "x", &Vector4Object::mVec, &Vector4::x);
        RegisterAutoField(TypeVector4Object, "y", &Vector4Object::mVec, &Vector4::y);
        RegisterAutoField(TypeVector4Object, "z", &Vector4Object::mVec, &Vector4::z);
        RegisterAutoField(TypeVector4Object, "w", &Vector4Object::mVec, &Vector4::w);

        RegisterAutoMethod(TypeVector4Object, "set", &Vector4Object::setRanged,{}, "Set by Vector4, Vector or single values");


    }
    // -------------------------------------------------------------------------
    std::string Vector4Object::toString() {
        char buffer[64];
        snprintf(buffer, sizeof(buffer), "%f %f %f %f", mVec.x, mVec.y, mVec.z, mVec.w);
        return std::string(buffer);
    }
    // -------------------------------------------------------------------------
    Vector4Object* Vector4Object::setRanged(TypedRangeArray<Value,1,3> args) {
        return set(args);
    }
    Vector4Object* Vector4Object::set( ValueSpanConst args) {
        if (args.size() == 1 && args[0].isObjectPointer()){
            ValueObject* obj = args[0].asPointerObject();
            if (obj->mType == TypeVector4Object) [[likely]] {
                mVec = static_cast<Vector4Object*>(obj)->mVec;
                return this;
            } else if (obj->mType == TypeVectorObject) {
                VectorValueObject* vec = static_cast<VectorValueObject*>(obj);
                const  ValueVector& elements = vec->getElements();
                size_t vecSize = elements.size();
                if (vecSize > 0 ) mVec.x = elements[0].getDouble();
                if (vecSize > 1 ) mVec.y = elements[1].getDouble();
                if (vecSize > 2 ) mVec.z = elements[2].getDouble();
                if (vecSize > 2 ) mVec.w = elements[3].getDouble();
                return this;
            }
            return nullptr;
        }

        if (args.size() > 0 ) mVec.x = args[0].getDouble();
        if (args.size() > 1 ) mVec.y = args[1].getDouble();
        if (args.size() > 2 ) mVec.z = args[2].getDouble();
        if (args.size() > 3 ) mVec.w = args[3].getDouble();
        return this;
    }

    // -------------------------------------------------------------------------
    // Register
    // -------------------------------------------------------------------------

    void RegisterPointVectorObjectFunctions(Environment& env) {
        static bool registered = false; if (registered) return; registered = true;

        using namespace FunctionMap;

        Vector2Object::RegisterSymbols();
        Vector3Object::RegisterSymbols();
        Vector4Object::RegisterSymbols();

        REGISTER_STRUCT_NAMED(Point3F,"Point3F")
            .addField("x", &Point3F::x)
            .addField("y", &Point3F::y)
            .addField("z", &Point3F::z);

       REGISTER_HANDLE_NAMED(Point3F*,"Point3FPtr")
            .addField("x", &Point3F::x)
            .addField("y", &Point3F::y)
            .addField("z", &Point3F::z);

        RegisterAutoFunction("Point3F",[](float x ,float y,float z)->Point3F{
            return Point3F(x,y,z);
        }, std::make_tuple(0.0,0.0,0.0), "Construct a Point3F.");

    }
}
