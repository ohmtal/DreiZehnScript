     RegisterAutoFunction("rl::SetShaderValueV",[](Shader shader,U32 locIndex,const std::vector<float>& floats,U32 uniformType, U32 count) {
         if (count >= floats.size()) {
             Tools::errorf("Count (%u) verflow floats size(%zu)!",count,floats.size());
             return;
         }
         SetShaderValueV(shader,locIndex,&floats[0],uniformType,count);
     },{},"Set shader uniform value vector");

     // shaderLocationIndex NOTE  like C: mShader.locs[SHADER_LOC_VECTOR_VIEW] =
     RegisterAutoFunction("rl::SetShaderLocation",[](Shader shader,U32 locIndex,S32 shaderLocation) {
         shader.locs[locIndex] = shaderLocation;
     });
     // NOTE like C: mShader.locs[SHADER_LOC_VECTOR_VIEW] = GetShaderLocation(mShader, "viewPos");
     RegisterAutoFunction("rl::SetShaderLocationByUniformName",[](Shader shader,U32 locIndex,const char* uniformName) {
         shader.locs[locIndex] = GetShaderLocation(shader, uniformName);
     });
     // NOTE  like C: mShader.locs[SHADER_LOC_VECTOR_VIEW]
     RegisterAutoFunction("rl::GetShaderLocsLocation",[](Shader shader,U32 locIndex,const char* uniformName) {
         return shader.locs[locIndex];
     });
