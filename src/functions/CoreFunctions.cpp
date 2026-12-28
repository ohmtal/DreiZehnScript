//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Core + Help Commands + sys commands
//-----------------------------------------------------------------------------
#include <string>
#include <algorithm>
#include <sstream>

#include "Globals.h"
#include "toolbox/Tools.h"
#include "core/FunctionMap.h"
#include "ScriptLoader.h"
#include "core/GarbageCollection.h"
#include "Environment.h"
#include "core/engineApi.h"


namespace DreiZehn {

    namespace Core {
        Value Eval(const std::string& command, Environment& env) {
            std::stringstream stream(command);

            if (DreiZehn::Globals::ByteCodeMode) {
                return DreiZehn::RunScriptStreamByteCode(stream, env);
            } else {
                return Value(DreiZehn::RunScriptStream(stream, env));
            }
        }

        bool IsFunction(const std::string& funcName) {
            uint32_t nameTokenSymbolId = SymbolTable::insert(funcName);
            return FunctionMap::IsFunction(nameTokenSymbolId);
        }
    } // namespace Core

    // =============================================================================
    // --- RegisterCoreFunctions ---
    // =============================================================================
    void RegisterCoreFunctions( Environment& env) {
        static bool registered = false; if (registered) return; registered = true;
        using namespace FunctionMap;


        RegisterAutoFunction("core::clone", [](Value from)->Value
        {
            if (from.isAnyNativeStruct()) {
                if (!NativeStructRegistry::canClone(from)) return NaNValue;
                return NativeStructRegistry::clone(from);
            }
            if (from.isObjectPointer()) {
                ValueObject* cloneParent = from.asPointerObject();
                if (cloneParent->mSupportClone) {
                    ValueObject* clone = cloneParent->clone();
                    return Value(clone);
                }
                return NaNValue;
            }
            return Value(from);
        },{}, "return a clone a of value or NaN if not supported");
        // ------
        RegisterAutoFunction("core::toString", [](Value from)-> std::string
        {
            return from.toString();
        },{}, "return the string representation of the value");

        // ---------------------------------------------------------------------
        // CORE
        // ---------------------------------------------------------------------
        RegisterFunction("core::eval", [&env](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1 || !args[0].isString()) {
                Tools::errorf("Usage: core::eval codelet\n");
                ret = NumberNullValue;
                return true;
            }
            ret = Core::Eval(args[0].getStringRef(), env);
            return true;
        }, "run a script embedded in a string");
        // ---------------------------------------------------------------------
        RegisterFunction("core::isFunction", [&env](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1 || !args[0].isString()) {
                Tools::errorf("Usage: core::isFunction functionname\n");
                ret = NumberNullValue;
                return true;
            }

            // uint32_t nameTokenSymbolId = SymbolTable::insert(args[0].getStringRef());
            // ret = Value(FunctionMap::IsFunction(nameTokenSymbolId));

            ret = Value(Core::IsFunction(args[0].getStringRef()));

            return true;
        }, "return if a function exists or not. useful to check a include failed");
        // ---------------------------------------------------------------------
        RegisterFunction("core::getTypeName", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) {
                Tools::errorf("Usage: core::getTypeName value");
                return false;
            }
            ret = Value(args[0].getTypeName());
            return true;
        }, "get the value type name (see also getType for integer result )");
        // ---------------------------------------------------------------------
        // Let the console Breath ... return a boolean can also be used to cancel
        // a main loop in script
        // ---------------------------------------------------------------------
        RegisterFunction("core::breath", [](ValueSpan args, Value& ret) -> bool {
            ret =  Value(BaseBreath());
            // keep it or removed it ?!! - mhhh slowdown ?!
            GarbageCollection::runForced();
            return true;
        }, "let the programm breath - usally used for console.");
        // ---------------------------------------------------------------------
        // sleep ms
        // ---------------------------------------------------------------------
        RegisterFunction("core::sleep", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) {
                 Tools::errorf("Usage: core::sleep ms\n");
                 return false;
            }
            Tools::sleep(args[0].asUInt());
            return true;
        }, "sleep for x ms");

        // ---------------------------------------------------------------------
        // time
        // ---------------------------------------------------------------------
        RegisterFunction("core::time", [](ValueSpan args, Value& ret) -> bool {
            ret = Value(Tools::time());
            return true;
        }, "get the unix timestamp");

        RegisterFunction("core::date", [](ValueSpan args, Value& ret) -> bool {
            if (!args.empty() && !args[0].isString()) {
                Tools::errorf("Usage core::date [strng format] [double time ]\n");
                return true;
            }
            std::string fmt = (args.size() > 0) ? args[0].getStringRef() : "%Y-%m-%d %H:%M:%S";
            double ts = (args.size() > 1) ? args[1].getDouble() : -1.0;

            ret = Value(Tools::date(fmt, ts));
            return true;
        }, "Usage core::date format [double time]."
            "\nExample: core::date \"%Y-%m-%d %H:%M:%S\"");

        RegisterFunction("core::dateutc", [](ValueSpan args, Value& ret) -> bool {
            if (!args.empty() && !args[0].isString()) {
                Tools::errorf("Usage core::dateutc [string format] [double time ]\n");
                return true;
            }
            std::string fmt = (args.size() > 0) ? args[0].getStringRef() : "%Y-%m-%d %H:%M:%S UTC";
            double ts = (args.size() > 1) ? args[1].getDouble() : -1.0;

            ret = Value(Tools::date(fmt, ts, true));
            return true;
        }, "Usage core::dateutc format [double time ]"
           "\nExample: core::dateutc \"%Y-%m-%d %H:%M:%S\"");
        // ---------------------------------------------------------------------
        // Garbage collection
        // ---------------------------------------------------------------------
        RegisterFunction("core::gc", [](ValueSpan args, Value& ret) -> bool {
            GarbageCollection::run();
            return true;
        }, "Run the GarbageCollection manually");

        RegisterFunction("core::gcGetObject", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() < 1) {
                ret =  NumberNullValue;
                Tools::errorf("Usage: core::gcGetObject index");
                return true;
            }
            ValueObject* obj = GarbageCollection::getValueObject(args[0].getUInt());
            if (obj) ret = Value(obj); else ret = NumberNullValue;
            return true;
        }, "Get a value out of GarbageCollection - this is for debug purposes only!");


        RegisterFunction("core::printgc", [](ValueSpan args, Value& ret) -> bool {
            int displaymode = args.size() > 0 ? args[0].getInt() : 0;
            GarbageCollection::print(displaymode);
            if (displaymode == 0) NativeStructRegistry::printAllStats();
            return true;
        }, "Print the current GarbageCollection objects, call it with param 1 to show only the not assigned or 2 to show abnorm assignements");
        // ---------------------------------------------------------------------
        RegisterFunction("core::printGlob", [&env](ValueSpan args, Value& ret) -> bool {
            Tools::printf("---------------- Globals ------------------\n");
            env.printGlobals();
            Tools::printf("------------------------------------------------------\n");
            return true;
        }, "Print all global variables.");

        // ---------------------------------------------------------------------
        // Help
        // ---------------------------------------------------------------------
        RegisterFunction("help", [](ValueSpan args, Value& ret) -> bool {
            Tools::printf("---------------- DreiZehn Help ------------------\n");
            Tools::printf(
                "help::syntax    => print syntax informations.\n"
                "help::function  => print the available Function\n"
                "help::objects   => print the available Object-Types\n"
                "help::const     => print the registered Constants\n"
            );
            return true;
        }, "print the help overview");
        RegisterFunction("help::syntax", [](ValueSpan args, Value& ret) -> bool {
            Tools::printf(
                "Basics\n"
                "- parameters for functions can be simple written word by word.\n"
                "    Exception: when you call a method you have to add parantheses\n"
                "    Example: example `print (myobj->getX) (myobj->getX)`\n"
                "- Static functions like Array::new are separated by '::'\n"
                "- Tool functions first character should by lowercase: core::gc\n"
                "- Objects first character should by uppercase: Array::new\n"
                "- Object fields can be accessed by Dot '.' Separator: myVector.x = 3\n"
                "- Object methods can be called with the Arrow '->' like Array->print\n"
                "- optional ';' is a line break for the code so it's the same as your write it in a new line.\n"
                "Syntax examples:\n"
                "Operators: '+' '-' '*' '/' '|' '||' '&' '&&' '>>' '<<'\n"
                "Operators: '>' '<' '==' '!='\n"
                "Inline Operators: '++' '--'\n"
                "Assigment: '=' '+=' '-=' '*=' '/'\n"
                "String concat: '..' '.=' \n"
                " ------------- \n"
                "Iterators:\n"
                "for i 1 10; print i; end ==> print i from 1 to inclusive 10 \n"
                "forRange i 10; print i; end => print i from 0 to 9\n"
                "forEach obj myObjVec; print o; end => print each obj inside myObjVec\n"
                "i = 0;while i < 10; print i; i++; end => print i from 0 to 9\n"
                "Note: `break` break the current loop.\n"
                " ------------- \n"
                "Condition:\n"
                "i = 4; if i == 4; print \"It's four\"; else  print \"It's not four\";end\n"
                " ------------- \n"
                "Function Declaration\n"
                "fn myFunction param1 param2; print param1 param2; end; myFunction 21 22\n"
                "\n"

            ) ;
            return true;
        }, "basic Syntax informations");


        // ---------------------------------------------------------------------
        RegisterFunction("help::function", [](ValueSpan args, Value& ret) -> bool {
            bool doFilter = false;
            std::string filter;
            if (!args.empty() && args[0].isString()) {
                filter = args[0].getString();
                if (!filter.empty()) doFilter = true;
            }

            struct NamedFunction {
                uint32_t key;
                std::string name;
            };
            std::vector<NamedFunction> filteredFunctions;

            for (const auto& [key, value] : RegisteredFunctions) {
                std::string name = SymbolTable::getName(key);
                if (!doFilter || name.find(filter) != std::string::npos) {
                    filteredFunctions.push_back({key,name});
                }
            }

            std::vector<std::string> scriptNames;
            for (const auto& [key, value] : RegisteredScriptFunctions) {
                std::string name = SymbolTable::getName(key);
                if (!doFilter || name.find(filter) != std::string::npos) {
                    scriptNames.push_back(name);
                }
            }

            std::sort(filteredFunctions.begin(), filteredFunctions.end(),
                      [](const NamedFunction& a, const NamedFunction& b) {
                          return a.name < b.name;
                      }
            );

            std::sort(scriptNames.begin(), scriptNames.end());

            Tools::printf("  --- Functions [%zu/%zu] --- \n", filteredFunctions.size(), RegisteredFunctions.size());
            for (const auto& func : filteredFunctions) {
                uint32_t strId =  getFunctionDescStrId(func.key);
                const std::string desc = (strId > 0 ) ? StringTable::get(strId) : "";
                Tools::printf("  - %-30s %s\n", func.name.c_str(), desc.c_str());
            }

            if (scriptNames.size() > 0) {
                Tools::printf("  --- Script Functions [%zu/%zu] --- \n", scriptNames.size(), RegisteredScriptFunctions.size());
                for (const std::string& name : scriptNames) {
                    Tools::printf("  - %s \n", name.c_str());
                }
            }

            return true;
        }, "list the registered functions. you can call it with a filter like `help::function \"str\"`");

        // ---------------------------------------------------------------------
        RegisterFunction("help::objects", [](ValueSpan args, Value& ret) -> bool {

            if (args.size() > 0) {
                int id = 0;

                if (args[0].isString()) {
                    for (auto ot: gUserObjectDefintions) {
                        if (args[0].getStringRef() == ot.mName) {
                            break;
                        }
                    }
                } else {
                    id = args[0].getInt();
                }

                if (id > 0 && id < gUserObjectDefintions.size()) {

                    Tools::printSeparator(80, std::string(gUserObjectDefintions[id].mName + "  [" + std::to_string(id) + "]").c_str());
                    for (int i = 0; i < gUserObjectDefintions[id].mProperties.size(); i++) {
                        Tools::printf(" %s%s  :: %s\n",
                                      gUserObjectDefintions[id].mProperties[i].isMethod() ? "->" : ".",
                                      gUserObjectDefintions[id].mProperties[i].getName().c_str(),
                                      gUserObjectDefintions[id].mProperties[i].getHelp().c_str()

                        );
                    }
                    // ----------------
                    // base properties
                    Tools::printSeparator(80,"base methods and fields");
                    for (int i = 0; i < gUserObjectDefintions[0].mProperties.size(); i++) {
                        Tools::printf(" %s%s  :: %s\n",
                                      gUserObjectDefintions[0].mProperties[i].isMethod()? "->" : ".",
                                      gUserObjectDefintions[0].mProperties[i].getName().c_str(),
                                      gUserObjectDefintions[0].mProperties[i].getHelp().c_str()
                        );
                    }

                }
            } else {
                Tools::printSeparator(80,"Object Types");
                for (int i = 1; i < gUserObjectDefintions.size(); i++) {
                    Tools::printf("%d: %s\n",i, gUserObjectDefintions[i].mName.c_str());
                }
                Tools::printf("\n** To get fields and methods of an object use: help::objects \"String\"\n");
            }
            return true;
        }, "list the registered object types. can be called with parameter id of the object type");
        // ---------------------------------------------------------------------

        RegisterFunction("help::const", [](ValueSpan args, Value& ret) -> bool {
            bool doFilter = false;
            std::string filter;
            if (!args.empty() && args[0].isString()) {
                filter = args[0].getString();
                if (!filter.empty()) doFilter = true;
            }


            std::vector<std::string> constNames;
            for (const auto& [key, value] : RegisteredConstants) {
                std::string name = SymbolTable::getName(key);
                if (!doFilter || name.find(filter) != std::string::npos) {
                    constNames.push_back(name);
                }
            }


            std::sort(constNames.begin(), constNames.end());

            Tools::printf("  --- Constants [%zu/%zu] --- \n", constNames.size(), RegisteredConstants.size());
            for (const std::string& name : constNames) {
                // lazy recover
                const uint32_t id = SymbolTable::insert(name);
                Value value = RegisteredConstants[id];
                Tools::printf(" %20s = %s\n", name.c_str(), value.toString().c_str());
            }



            return true;
        }, "list all registerd constants can be called with a filter.");

        // ---------------------------------------------------------------------
    } //RegisterCoreFunctions

} //namespace
