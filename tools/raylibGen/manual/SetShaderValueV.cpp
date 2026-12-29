     RegisterAutoFunction("rl::SetShaderValueV",[](Shader shader,U32 locIndex,const std::vector<float>& floats,U32 uniformType, U32 count) {
         if (count >= floats.size()) {
             Tools::errorf("Count (%u) verflow floats size(%zu)!",count,floats.size());
             return;
         }
         SetShaderValueV(shader,locIndex,&floats[0],uniformType,count);
     },{},"Set shader uniform value vector");

