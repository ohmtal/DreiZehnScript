//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Glue and Module Registry / import
//-----------------------------------------------------------------------------
#include "DreiZehn.h"
#include "Environment.h"

#include "core/BaseObjects.h"
#include "core/VectorFunctions.h"
#include "functions/PointVectorObjectFunctions.h"
#include "functions/FileFunctions.h"
#include "ScriptLoader.h"
#include "core/GarbageCollection.h"


namespace DreiZehn {

void ShutDown() {
    GarbageCollection::run(true);
}

    // VariableMarshaller gMarshall;
void Init(Environment& env, int argc, char* argv[], Tools::LogCallback customLogHandler ) {
    static bool registered = false; if (registered) return; registered = true;

    if (customLogHandler) Tools::LogHandler = customLogHandler;

    RegisterBaseObject(env);
    RegisterVectorFunctions(env);

    // Globals::Marshall = &gMarshall;

    // char buffer[256];
    VectorValueObject* obj = new VectorValueObject();
    FunctionMap::RegisterConstants("sys::args", Value(obj));
    for (int i = 0; i < argc; i++) {
        // snprintf(buffer, sizeof(buffer), "%d" , i);
        // obj->insertUpdateDynamicField(SymbolTable::insert(buffer), Value(std::string(argv[i])));
        obj->pushElement(Value(std::string(argv[i])));
    }


    using namespace FunctionMap;


    ModuleRegistry::Register("Core", RegisterCoreFunctions);
    ModuleRegistry::Register("NativeStruct", RegisterNativeStructFunctions);
    ModuleRegistry::Register("Math", RegisterMathFunctions);
    ModuleRegistry::Register("String", RegisterStringFunctions);
    //moved to base! ModuleRegistry::Register("Vector", RegisterVectorFunctions);
    ModuleRegistry::Register("Debug", RegisterDebugFunctions);
    ModuleRegistry::Register("PointVector", RegisterPointVectorObjectFunctions);
    ModuleRegistry::Register("File", RegisterFileFunctions);
    ModuleRegistry::Register("Sys", RegisterSysFunctions);


    // ---------------------------------------------------------------------
    // also push some CORE Constants here:
    RegisterConstants("true", Value(1));
    RegisterConstants("false", NumberNullValue);
    RegisterConstants("NaN", NaNValue);
    RegisterConstants("null", NumberNullValue);

    // ---------------------------------------------------------------------

    RegisterConstants("type::float",    (int32_t)ValueType::Double);
    RegisterConstants("type::integer",  (int32_t)ValueType::Int);
    RegisterConstants("type::object",  (int32_t)ValueType::ObjectPointer);
    RegisterConstants("type::struct",  (int32_t)ValueType::NativeStruct);
    RegisterConstants("type::string",  (int32_t)ValueType::StringId);

    RegisterFunction("getType", [&env](ValueSpan args, Value& ret ) -> bool {
        if (args.size() != 1) {
            Tools::errorf("Usage: getType value. return the type id of the expression. (Example: Type::float)");
            ret =  Value(-1);
            return true;
        }
        ret = Value((int) args[0].getType());
        return true;
    } ,"Usage: getType value. return the type id of the expression. (Example: Type::float)");



    // ---------------------------------------------------------------------
    // -------- print --------------
    // ---------------------------------------------------------------------
    RegisterFunction("print", [](ValueSpan args, Value& ret) -> bool {
        std::string line = "";
        for ( auto& value : args) {
            line = line + value.toString() + " ";
        }
        Tools::printf("%s\n", line.c_str());
        return true;
    }, "Print a line to console. @param value value value ...");

    RegisterFunction("printraw", [](ValueSpan args, Value& ret) -> bool {
        for ( auto& value : args) {
            value.print();
        }
        return true;
    }, "Print a line without linefeed to console. @param value value value ...");

    RegisterFunction("printSep", [](ValueSpan args, Value& ret) -> bool {
        std::string headline = "";
        U32 len = 80;
        if (args.size() > 0) len = args[0].getUInt();
        if (args.size() > 1) headline = args[1].toString();
        Tools::printSeparator(len, headline);
        return true;
    }, "Print a separator printSep([int len, str headline])");

    RegisterFunction("warn", [](ValueSpan args, Value& ret) -> bool {
        std::string line = "";
        for ( auto& value : args) {
            line = line + value.toString() + " ";
        }
        Tools::warnf("%s\n", line.c_str());
        return true;
    }, "Print a warning to console. @param value value value ...");

    RegisterFunction("error", [](ValueSpan args, Value& ret) -> bool {
        std::string line = "";
        for ( auto& value : args) {
            line = line + value.toString() + " ";
        }
        Tools::errorf("%s\n", line.c_str());
        return true;
    }, "Print a error to console. @param value value value ...");
    // ---------------------------------------------------------------------
    // run
    // ---------------------------------------------------------------------
    RegisterFunction("run", [&env](ValueSpan args, Value& ret) -> bool {
        if (Globals::ByteCodeMode) {
            Tools::errorf("Sorry cant run injected bytecode at the moment!\n");
            return false;
        }

        if (args.size() != 1) {
            Tools::errorf("file name requires for run, Usage: run filename\n");
            ret = NumberNullValue;
            return true;
        }

        if (args[0].isString() ) {
            Tools::printf("Loading Script: %s\n", args[0].getStringRef().c_str());
            bool success = false;
            success = RunScriptFile(args[0].getStringRef(), env, Globals::ByteCodeMode);

            ret = Value(success ? 1 : 0);
            return success;
        }


        Tools::errorf("file name requires for run\n");
        ret = NumberNullValue;
        return true;
    }, "Run a script file. @param filename");

    // ---------------------------------------------------------------------
    // list modules
    // ---------------------------------------------------------------------
    RegisterFunction("modules", [&env](ValueSpan args, Value& ret) -> bool {
        ModuleRegistry::Print();
        return true;
    }, "List all available modules which can be used by import");
    // ---------------------------------------------------------------------
    // int
    // ---------------------------------------------------------------------
    RegisterFunction("int::cast", [&env](ValueSpan args, Value& ret) -> bool {
        if (args.size() != 1) {
            Tools::errorf("Usage: int::cast value\n");
            return false;
        }
        if (args[0].isInt()) ret =  args[0];
        else
        if (args[0].isDouble()) ret = Value(args[0].getInt());
        else
        if (args[0].isString()) ret = Value( std::atoi( args[0].getStringRef().c_str()));
        else
        env.PrintRuntimeError("Cant cast pointer to integer!\n");

        return true;
    }, "cast any type to integer.");


    // ---------------------------------------------------------------------
    // float
    // ---------------------------------------------------------------------
    RegisterFunction("float::cast", [&env](ValueSpan args, Value& ret) -> bool {
        if (args.size() != 1) {
            Tools::errorf("Usage: float::cast value\n");
            return false;
        }
        if (args[0].isDouble()) ret =  args[0];
        else
        if (args[0].isInt()) ret = Value(args[0].getDouble());
        else
        if (args[0].isString()) ret = Value( std::atof( args[0].getStringRef().c_str()));
        else
        env.PrintRuntimeError("Cant cast pointer to float!\n");

        return true;
    }, "cast any type to float");
    // ---------------------------------------------------------------------
    // NaN
    // ---------------------------------------------------------------------
    RegisterFunction("isNaN", [&env](ValueSpan args, Value& ret) -> bool {
        if (args.size() != 1) {
            Tools::errorf("Usage: isNaN value\n");
            return false;
        }
        ret = NaNValue == args[0];
        return true;
    }, "return if it's a NaN Value");


}

} //namespace

