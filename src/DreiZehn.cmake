    cmake_minimum_required(VERSION 3.24)
# -----------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(FORCE_02 ON)
set(BUILD_WITH_FORCEO2 ${FORCE_02} CACHE BOOL "Build Application Release with -02 on gcc")
# -02 is faster on gcc (StarField2 > 300fps instead of 250fps)!!!
if(NOT MSVC AND BUILD_WITH_FORCEO2)
    set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")
    set(CMAKE_C_FLAGS_RELEASE "-O2 -DNDEBUG")
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_definitions(DREIZEHN_DEBUG)
endif()


# # option(DREIZEHN_ENABLE_NATIV_FIELDS "DreiZehn: Enable EXPERIMENTAL Nativ field Types in Objects" OFF)
# # if (DREIZEHN_ENABLE_NATIV_FIELDS)
# #      add_compile_definitions(DREIZEHN_NATIV_FIELD_TYPES)
# # endif()


option(DREIZEHN_ENABLE_VM_TRACE_DEBUG "DreiZehn: Enable VM Trace debug - print opcode every time it's executed!" OFF)
if (DREIZEHN_ENABLE_VM_TRACE_DEBUG)
     add_compile_definitions(DEBUG_TRACE_EXECUTION)
endif()



set(DREIZEHN_SRC

    # core
    ${CMAKE_CURRENT_LIST_DIR}/core/AstNode.h
    ${CMAKE_CURRENT_LIST_DIR}/core/AstNode.cpp
    ${CMAKE_CURRENT_LIST_DIR}/core/Token.cpp
    ${CMAKE_CURRENT_LIST_DIR}/core/Token.h

    ${CMAKE_CURRENT_LIST_DIR}/core/BaseObjects.h
    ${CMAKE_CURRENT_LIST_DIR}/core/BaseObjects.cpp
    ${CMAKE_CURRENT_LIST_DIR}/core/FunctionMap.h
    ${CMAKE_CURRENT_LIST_DIR}/core/FunctionMap.cpp
    ${CMAKE_CURRENT_LIST_DIR}/core/FunctionCache.h
    ${CMAKE_CURRENT_LIST_DIR}/core/FunctionCache.cpp
    ${CMAKE_CURRENT_LIST_DIR}/core/GarbageCollection.h
    ${CMAKE_CURRENT_LIST_DIR}/core/GarbageCollection.cpp


    ${CMAKE_CURRENT_LIST_DIR}/core/ValueMathFunc.h
    ${CMAKE_CURRENT_LIST_DIR}/core/ValueMathFunc.cpp

    ${CMAKE_CURRENT_LIST_DIR}/core/Value.h
    ${CMAKE_CURRENT_LIST_DIR}/core/Value.cpp
    ${CMAKE_CURRENT_LIST_DIR}/core/ValueObject.h
    ${CMAKE_CURRENT_LIST_DIR}/core/ValueObject.cpp

    ${CMAKE_CURRENT_LIST_DIR}/core/VectorFunctions.h
    ${CMAKE_CURRENT_LIST_DIR}/core/VectorFunctions.cpp
    ${CMAKE_CURRENT_LIST_DIR}/core/Types.h

    ${CMAKE_CURRENT_LIST_DIR}/Environment.h
    ${CMAKE_CURRENT_LIST_DIR}/Environment.cpp

    ${CMAKE_CURRENT_LIST_DIR}/ScriptLoader.h
    ${CMAKE_CURRENT_LIST_DIR}/ScriptLoader.cpp


    ${CMAKE_CURRENT_LIST_DIR}/syntax13/Syntax13.h
    ${CMAKE_CURRENT_LIST_DIR}/syntax13/Lexer.h
    ${CMAKE_CURRENT_LIST_DIR}/syntax13/Lexer.cpp
    ${CMAKE_CURRENT_LIST_DIR}/syntax13/Parser.h
    ${CMAKE_CURRENT_LIST_DIR}/syntax13/Parser.cpp

    # Functions and objects
    ${CMAKE_CURRENT_LIST_DIR}/functions/CoreFunctions.cpp
    ${CMAKE_CURRENT_LIST_DIR}/functions/DebugFunctions.cpp
    ${CMAKE_CURRENT_LIST_DIR}/functions/FileFunctions.h
    ${CMAKE_CURRENT_LIST_DIR}/functions/FileFunctions.cpp
    ${CMAKE_CURRENT_LIST_DIR}/functions/MathFunctions.cpp
    ${CMAKE_CURRENT_LIST_DIR}/functions/StringFunctions.cpp
    ${CMAKE_CURRENT_LIST_DIR}/functions/PointVectorObjectFunctions.h
    ${CMAKE_CURRENT_LIST_DIR}/functions/PointVectorObjectFunctions.cpp
    # ${CMAKE_CURRENT_LIST_DIR}/functions/PixelBufferFunctions.h
    # ${CMAKE_CURRENT_LIST_DIR}/functions/PixelBufferFunctions.cpp
    ${CMAKE_CURRENT_LIST_DIR}/functions/SysFunctions.cpp


    # ToolBox
    ${CMAKE_CURRENT_LIST_DIR}/toolbox/SymbolTable.h
    ${CMAKE_CURRENT_LIST_DIR}/toolbox/Tools.h
    ${CMAKE_CURRENT_LIST_DIR}/toolbox/Tools.cpp
    ${CMAKE_CURRENT_LIST_DIR}/toolbox/fluxStr.cpp
    ${CMAKE_CURRENT_LIST_DIR}/toolbox/fluxStr.h
    ${CMAKE_CURRENT_LIST_DIR}/toolbox/SysTools.h
    ${CMAKE_CURRENT_LIST_DIR}/toolbox/SysTools.cpp
    # ${CMAKE_CURRENT_LIST_DIR}/toolbox/PixelBuffer.h
    # ${CMAKE_CURRENT_LIST_DIR}/toolbox/PixelBuffer.cpp

    # Bytecode compiler
    ${CMAKE_CURRENT_LIST_DIR}/bytecode/CompilerScope.h
    ${CMAKE_CURRENT_LIST_DIR}/bytecode/CompilerScope.cpp
    ${CMAKE_CURRENT_LIST_DIR}/bytecode/VM.h
    ${CMAKE_CURRENT_LIST_DIR}/bytecode/VM.cpp
    ${CMAKE_CURRENT_LIST_DIR}/bytecode/VMStructure.h
    ${CMAKE_CURRENT_LIST_DIR}/bytecode/VMStructure.cpp
    ${CMAKE_CURRENT_LIST_DIR}/bytecode/Compiler.cpp


    # Templates
    ${CMAKE_CURRENT_LIST_DIR}/templates/BaseTypeTraits.h
    ${CMAKE_CURRENT_LIST_DIR}/templates/FunctionTraits.h
    ${CMAKE_CURRENT_LIST_DIR}/templates/Trampolin.h
    ${CMAKE_CURRENT_LIST_DIR}/templates/ValueTypeTraits.h


    # NativeStructs
    ${CMAKE_CURRENT_LIST_DIR}/nativeStruct/NativeStructsTemplates.h
    ${CMAKE_CURRENT_LIST_DIR}/nativeStruct/NativeStructHandler.h
    ${CMAKE_CURRENT_LIST_DIR}/nativeStruct/NativeStructHandler.cpp
    ${CMAKE_CURRENT_LIST_DIR}/nativeStruct/NativeStructRegistry.h
    ${CMAKE_CURRENT_LIST_DIR}/nativeStruct/NativeStructRegistry.cpp
    ${CMAKE_CURRENT_LIST_DIR}/nativeStruct/NativeStructStorage.h

    # Root
    ${CMAKE_CURRENT_LIST_DIR}/Globals.h
    ${CMAKE_CURRENT_LIST_DIR}/Globals.cpp
    ${CMAKE_CURRENT_LIST_DIR}/DreiZehn.h
    ${CMAKE_CURRENT_LIST_DIR}/DreiZehn.cpp

)

if (NOT DREIZEHN_SKIP_LIB)
    add_library(DreiZehn
        ${DREIZEHN_SRC}
    )

    target_include_directories(DreiZehn PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
