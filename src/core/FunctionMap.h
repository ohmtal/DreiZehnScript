//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Function Map
//-----------------------------------------------------------------------------
#pragma once

#include <functional>
#include <vector>
#include <span>
#include <string>
#include "Value.h"
#include "toolbox/SymbolTable.h"
#include "AstNode.h"
#include "bytecode/VMStructure.h"
#include "bytecode/CompilerScope.h"

namespace DreiZehn { class Environment; }
namespace DreiZehn::FunctionMap {
    using CallBack =  std::function< bool ( ValueSpan, Value& )>;
    using FuncLookupMap = std::unordered_map<uint32_t, CallBack>;

    // symbolId, stringId
    using DescLookupMap = std::unordered_map<uint32_t, uint32_t>;


    // Functions
    inline FuncLookupMap RegisteredFunctions;
    inline DescLookupMap RegisteredFunctionsDesc;

    inline void RegisterFunction(const std::string& name, CallBack cb, std::string desc = "") {
        uint32_t symId = SymbolTable::insert(name);
        RegisteredFunctions[symId ] = cb;
        if (!desc.empty()) {
            uint32_t strId = StringTable::insert(desc);
            RegisteredFunctionsDesc[symId] = strId;
        }
    }

    inline bool IsCFunction (uint32_t symbolId) {
        return RegisteredFunctions.find(symbolId) != RegisteredFunctions.end();
    }

    inline CallBack* GetCFunction (uint32_t symbolId) {
        auto it = RegisteredFunctions.find(symbolId);
        if (it != RegisteredFunctions.end())
            return &it->second;
        else
            return nullptr;
    }

    inline uint32_t getFunctionDescStrId(uint32_t symbolId) {
        auto it = RegisteredFunctionsDesc.find(symbolId);
        if (it != RegisteredFunctionsDesc.end()) {
            return it->second;
        }
        return 0;
    }


    // ---------------------------------------------------------------------
    inline bool ArgsCheckString( const char* command,ValueSpan args, uint32_t count) {
        if (args.size() < count ) {
            Tools::errorf("Usage: %s  [string value] %d times",command, count);
            return false;
        }

        for (int i = 0; i < count; i++) {
            if (!args[i].isString() ) {
                Tools::errorf("Usage: %s  [string value] %d times",command, count);
                return false;
            }
        }

        return true;
    }

    // --------------- SCRIPT FUNCTION ----------------------

    struct ScriptFunction {
        U32 symId; //NEW!
        std::vector<std::string> parameterNames;
        std::vector<std::shared_ptr<ASTNode>> body;

        U32 bytecodeAddress = U32_MAX; // set to invalid!
        U32 localVarCount = 0;
    };

    inline std::unordered_map<uint32_t, ScriptFunction> RegisteredScriptFunctions;

    inline bool IsScriptFunction(uint32_t symbolId) {
        return RegisteredScriptFunctions.find(symbolId) != RegisteredScriptFunctions.end();
    }

    inline ScriptFunction* GetScriptFunction (uint32_t symbolId) {
        auto it = RegisteredScriptFunctions.find(symbolId);
        if (it != RegisteredScriptFunctions.end())
            return &it->second;
        else
            return nullptr;
    }


    // Register an empty Script function
    ScriptFunction* RegisterScriptFunctionStub(const std::string& funcName, const std::vector<std::string>& parameters = {} );

    Value CallScriptFunction(Environment& env, const ScriptFunction* sf,ValueSpan args );

    bool ValidateLambda( const Value& arg, size_t minParams, const char* usageMsg, FunctionMap::ScriptFunction*& outSf);
    // -------------------------------------------------------------
    // combined for parser
    inline bool IsFunction (uint32_t symbolId) {
        return IsCFunction(symbolId) || IsScriptFunction(symbolId);
    }
    // -------------------------------------------------------------
    // Constants
    // -------------------------------------------------------------
    using ConstantsLookupMap = std::unordered_map<uint32_t, Value>;
    inline ConstantsLookupMap RegisteredConstants;

    inline Value* getConstants( uint32_t symbolId) {
        auto it = RegisteredConstants.find(symbolId);
        if (it != RegisteredConstants.end())
            return &it->second;
        else
            return nullptr;
    }

    inline void RegisterConstants(U32 symId, const Value& value) {

        Value* curConst = getConstants(symId);
        // if (curConst && curConst->isObjectPointer()) {
        //     curConst->asPointerObject()->setAssigned(false);
        // }
        if (curConst)  curConst->Release();
        // if (value.isObjectPointer()) {
        //     value.asPointerObject()->setAssigned(true);
        // }
        value.Assign();
        RegisteredConstants[symId] = value;
    }

    inline U32 RegisterConstants(const std::string& name, const Value& value) {
        U32 symId = SymbolTable::insert( name );
        RegisterConstants(symId, value);
        return symId;
    }

    #define REGISTER_CONST(constName) RegisterConstants(#constName, Value(constName))

    // -------------------------------------------------------------
    // List of registed modules
    // -------------------------------------------------------------
    typedef void(*ModuleCallback)(Environment& env);

    class ModuleRegistry {
    private:
        struct ModuleDef {
            std::string name = "";
            ModuleCallback callback = nullptr;
            bool isLoaded = false;

            int load(Environment& env) {
                if (isLoaded) return 2;
                if (!callback) return 0;
                callback(env);
                isLoaded = true;
                return 1;
            }
        };
        std::unordered_map<std::string, ModuleDef> modules;

        static ModuleRegistry& get() {
            static ModuleRegistry instance;
            return instance;
        }
    public:
        inline static uint32_t Register(const std::string& name, ModuleCallback callback) {
            return get().internalRegister(name, callback);
        }

        inline static bool Print() {
            return get().internalPrint();
        }

        inline static bool Load(std::string moduleName,  Environment& env) {
            return get().internalLoad(moduleName, env);
        }

        inline static bool LoadAll(Environment& env) {
            return get().internalLoadAll(env);
        }


        inline static bool isLoaded(std::string moduleName) {
            return get().internalIsLoaded(moduleName);
        }

    protected:
        bool internalRegister(const std::string& name, ModuleCallback callback) {
            uint32_t symId = SymbolTable::insert(name);
            if (internalIsRegistered(name)) {
                Tools::errorf("Module %s already registered!", name.c_str());
                return false;
            }

            ModuleDef def;
            def.name = name;
            def.callback = callback;
            def.isLoaded = false;
            modules[name] = def;
            return symId;
        }

        bool internalIsRegistered(std::string moduleName) {
            auto it = modules.find(moduleName);
            return  ( it != modules.end() );
        }

        bool internalIsLoaded(std::string moduleName) {
            auto it = modules.find(moduleName);
            return  (it != modules.end() && it->second.isLoaded);
        }

        bool internalPrint( ) {
            Tools::printf("Module Registry:\n");
            for ( auto& [key, value] : modules)  {
                Tools::printf("  [%10s] %s\n", value.isLoaded ? "imported": "available", value.name.c_str() );
            }
            return true;
        }

        bool internalLoadAll( Environment& env) {
            // Tools::printf("Import all modules:\n");
            for ( auto& [key, value] : modules)  {
                int res = value.load(env);
                // if (res == 1) Tools::printf("     - %s: %s\n", value.name.c_str(), "OK");
                // else if (res == 0) Tools::printf("     - %s: %s\n", value.name.c_str(), "FAIL");
            }
            return true;
        }
        bool internalLoad(std::string moduleName, Environment& env) {
            auto it = modules.find(moduleName);
            if (it != modules.end()) {
                int res = it->second.load(env);
                // if (res == 1)  Tools::printf("Import: %s: %s\n", it->second.name.c_str(), "OK");
                // else if (res == 0) Tools::printf("Import: %s: %s\n", it->second.name.c_str(), "FAIL");
                return res != 0;
            }
            return false;
        }
    };

    // -------------------------------------------------------------
    // Events
    // -------------------------------------------------------------


    struct ScriptEvent {
        Environment* envPtr = nullptr;
        FunctionMap::ScriptFunction* sf = nullptr;
        std::string desc = "";
    };

    inline std::vector<ScriptEvent*> ScriptEvents;


    void RegisterScriptEvent( Environment* envPtr, ScriptEvent& event,
                              const std::string& funcName, const std::vector<std::string>& parameters
                              , const std::string& desc );
    Value FireScriptEvent(Environment& env, const ScriptEvent& event, ValueVector arguments);


} //namespace DreiZehn::FunctionMap


