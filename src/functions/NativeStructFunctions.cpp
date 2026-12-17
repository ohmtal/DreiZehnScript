#include "core/engineApi.h"
#include "core/VectorFunctions.h"

namespace DreiZehn {


    void RegisterNativeStructFunctions(Environment& env) {

        // ------
        RegisterAutoFunction("struct::toVector", [](Value from)->Value
        {
            if (!from.isAnyNativeStruct()) return NaNValue;
            VectorValueObject* obj = new VectorValueObject();
            obj->getElementsRef()  = NativeStructRegistry::structToValueVector(from);
            return Value(obj);
        },{}, "copy native struct members into a Vector Object or NaN if not supported");
        // ------

    }
} //namespace
