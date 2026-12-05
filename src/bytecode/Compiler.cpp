//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------

#include "Environment.h"
#include "bytecode/VM.h"
#include "bytecode/CompilerScope.h"
#include "bytecode/VMStructure.h"


namespace DreiZehn {

    // -------------------------------------------------------------------------
    // static func CompileScriptFunction
    // -------------------------------------------------------------------------
    bool VM::CompileScriptFunction(FunctionMap::ScriptFunction* sf, Environment& env
            , BytecodeChunk& chunk, CompilerScope& scope)
    {
        if (!sf) return false;

        // when running jump over definition
        chunk.emitOP(OP_JUMP);
        U32 jumpOffset = chunk.tell();
        chunk.emit(0); //placeholder

        // here we start
        sf->bytecodeAddress = chunk.tell();

        CompilerScope funcScope;

        for (U32 u = 0; u <  sf->parameterNames.size(); u++) {
            funcScope.insert(u);
        }

        for (auto& statement : sf->body) {
            statement->compile(env, chunk, funcScope, ValueType::NONE);
        }

        // NOTE:
        // if the function did not return a value before i add a return
        // value 0 here.
        // i could check a return was emitted but to be sure this is better.
        // cost 3 slots = 12 bytes on every script function.
        chunk.emitOP(OP_PUSH_VALUE);
        chunk.emitValue(NumberNullValue);
        chunk.emitOP(OP_RETURN);

        sf->localVarCount = funcScope.getLocalCount();

        chunk.patch(jumpOffset, chunk.tell());


        return true;
    }
    // -------------------------------------------------------------------------
    // Post Compile - Add the script functions from outside!
    // -------------------------------------------------------------------------
    bool VM::PostCompile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope) {
        for (auto& sfPair: FunctionMap::RegisteredScriptFunctions) {
            FunctionMap::ScriptFunction* sf = &sfPair.second;
            if (sf->bytecodeAddress == U32_MAX) {
                #ifdef DREIZEHN_DEBUG
                Tools::infof("POST COMPILE FUNCTION: %s [%p][sym:%u]\n"
                    , SymbolTable::getName(sfPair.first).c_str()
                    , (void*)sf, sfPair.first);
                #endif
                if (!CompileScriptFunction(sf,env,chunk,scope)) {
                    Tools::errorf("Post compile error: failed to compile script function: %s\n",
                                  SymbolTable::getName(sfPair.first).c_str());
                    return false;
                }
            }
        }
        return true;
    }

    // -------------------------------------------------------------------------
    // Main Compile
    // -------------------------------------------------------------------------
    bool VM::Compile( ASTNode* node, Environment& env
        , BytecodeChunk& chunk, CompilerScope& scope)
    {
        if (!node) return false;

        switch(node->mNodeType) {
            case NodeType::MainBlock:
            case NodeType::BlockStatement:
            {
                auto* flowStmt = static_cast<BlockStatement*>(node);
                if (!flowStmt->compile(env, chunk, scope, ValueType::NONE)) return false;
                break;
            }

            default:
                Tools::errorf("UNKNOWN Expression Compile: %s\n", NodeTypeToString(node->mNodeType));
                return false;
        }

        if (!PostCompile(env,chunk,scope)) return false;

        chunk.emitOP(OP_EXIT);


        return true;
    }
    // -------------------------------------------------------------------------
    Value VM::compileExec(Environment& env, ASTNode* node) {
        if (!node) return NumberNullValue;

        BytecodeChunk& chunk = mChunk;
        U32 offset = chunk.tell();

        // CompilerScope scope;
        if (!Compile(node, env, chunk, mCompilerScope)) {
            Tools::errorf("Failed to compile code!\n");
            return NumberNullValue;
        }
        Value res = runVM(env, chunk,mCompilerScope.getLocalCount(), offset);
        #ifdef DEBUG_TRACE_EXECUTION
        Tools::printf("*** CompileExec VALUE IS: %s\n", res.toString().c_str());
        #endif
        return res;
    }
}
