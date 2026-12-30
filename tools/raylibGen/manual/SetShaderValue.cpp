
     RegisterAutoFunction("rl::SetShaderValue",[](Shader shader,int locIndex,const Value& value,int uniformType ) -> bool{
         if (uniformType >= 0 && uniformType <= 3) {
            ValueVector values = {};
            if (value.isAnyNativeStruct()) {
                values = NativeStructRegistry::structToValueVector(value);
            } else if (value.isObjectPointer()) {
                if (value.asPointerObject()->getType() != TypeVectorObject ) return false;
                values = static_cast<VectorValueObject*>(value.asPointerObject())->getElements();
            } else {
                return false;
            }

             float floats[4];
             for (int i = 0; i < 4; i++) {
                 if (values.size() > i) floats[i] = values[i].getFloat();
                 else floats[i] = 0.f;
             }
             SetShaderValue(shader,locIndex,floats,uniformType);
             return true;
         } else if (uniformType == 4) {
             int ints[4] = {0,0,0,0};
             ints[0] = value.getInt();
             SetShaderValue(shader,locIndex,ints,uniformType);
             return true;
         } else {
             Tools::errorf("Failed to set shader value. Invalud uniformtype:%i\n",uniformType);
             return false;
         }
         return false;
     },{},"Set shader uniform value");

