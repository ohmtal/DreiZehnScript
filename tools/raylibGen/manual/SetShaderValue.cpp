     RegisterAutoFunction("rl::SetShaderValue",[](Shader shader,int locIndex,ValueVector values,int uniformType ) {
         if (uniformType >= 0 && uniformType <= 3) {
             float floats[4];
             for (int i = 0; i < 4; i++) {
                 if (values.size() > i) floats[i] = values[i].getFloat();
                 else floats[i] = 0.f;
             }
             SetShaderValue(shader,locIndex,floats,uniformType);
         } else if (uniformType == 4) {
             int ints[4] = {0,0,0,0};
             if (values.size() > 0) ints[0] = values[0].getInt();
             SetShaderValue(shader,locIndex,ints,uniformType);
         } else {
             Tools::errorf("Failed to set shader value. Invalud uniformtype:%i\n",uniformType);
         }
     },{},"Set shader uniform value");
