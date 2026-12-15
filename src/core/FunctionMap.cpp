//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Value Object
//-----------------------------------------------------------------------------
#include <vector>

#include <string.h>

#include "Value.h"
#include "FunctionMap.h"
#include "Environment.h"
#include "bytecode/VM.h"

namespace DreiZehn::FunctionMap {
    // -------------------------------------------------------------------------
    Value CallScriptMethod(Environment& env, ValueObject* self, const ScriptFunction* sf,ValueSpan args )
    {
        if (sf) {

            if ( Globals::ByteCodeMode ) {

                BytecodeChunk& chunk =  env.getVM().getChunk();
                chunk.touchRollBack();

                size_t chunkArguments = args.size() + 1;
                uint32_t ip = chunk.tell();

                // object (self)
                uint32_t constIdx = chunk.addConstant(Value(self));
                chunk.addConstant(constIdx);
                chunk.emitOP(OP_CONST);
                chunk.emit(constIdx);

                // arguments
                for (auto& arg: args) {
                    uint32_t constIdx = chunk.addConstant(arg);
                    chunk.addConstant(constIdx);
                    chunk.emitOP(OP_CONST);
                    chunk.emit(constIdx);
                }

                // main function
                chunk.emitOP(OP_CALL_SF_FUNCTION);
                chunk.emit((U32)chunkArguments);

                // chunk.emit(sf->bytecodeAddress);
                // chunk.emit(sf->localVarCount);
                //pointer is shit! chunk.emitPointer(sf);
                chunk.emit(sf->symId);


                chunk.emitOP(OP_EXIT);

                Value result = env.getVM().runVM(env, chunk, env.getVM().getScope().getLocalCount(), ip);

                chunk.rollBack();
                return result;

            } else {
                auto& func = *(sf);
                env.pushLocalStack(sf->localVarCount);
                size_t funcParamCount = func.parameterNames.size();

                // self
                if (funcParamCount > 0) {
                    env.getLocal(0) = Value(self);
                }
                // arguments respect the self parameter before (-1)
                for (size_t i = 1; i < func.parameterNames.size(); i++) {
                    if (i <= args.size()) {
                        args[i-1].Assign();
                        env.getLocal(i) = args[i-1];
                    } else {
                        env.getLocal(i) = 0;
                    }
                }

                // // arguments
                // for (size_t i = 0; i < func.parameterNames.size(); ++i) {
                //     if (i < args.size()) {
                //         args[i].Assign();
                //         env.getLocal(i) = args[i];
                //     } else {
                //         env.getLocal(i) = 0;
                //     }
                // }

                for (auto& statement : func.body) {
                    FlowStatus status= env.execute(statement.get(), env);

                    if (status.signal == FlowSignal::Return) {
                        env.popLocalStack();
                        return status.returnValue;
                    }
                }
                env.popLocalStack();
                return NumberNullValue;
            }
        }
        return NumberNullValue;
    }

    // -------------------------------------------------------------------------
    Value CallScriptFunction(Environment& env,const ScriptFunction* sf, ValueSpan args)
    {
        if (sf) {

            if ( Globals::ByteCodeMode ) {

                BytecodeChunk& chunk =  env.getVM().getChunk();
                chunk.touchRollBack();

                size_t chunkArguments = args.size();
                uint32_t ip = chunk.tell();
                // arguments
                for (auto& arg: args) {
                    uint32_t constIdx = chunk.addConstant(arg);
                    chunk.addConstant(constIdx);
                    chunk.emitOP(OP_CONST);
                    chunk.emit(constIdx);
                }

                // main function
                chunk.emitOP(OP_CALL_SF_FUNCTION);
                chunk.emit((U32)chunkArguments);

                // chunk.emit(sf->bytecodeAddress);
                // chunk.emit(sf->localVarCount);
                //pointer is shit! chunk.emitPointer(sf);
                chunk.emit(sf->symId);


                chunk.emitOP(OP_EXIT);

                Value result = env.getVM().runVM(env, chunk, env.getVM().getScope().getLocalCount(), ip);

                chunk.rollBack();
                return result;

            } else {
                auto& func = *(sf);
                env.pushLocalStack(sf->localVarCount);

                for (size_t i = 0; i < func.parameterNames.size(); ++i) {
                    if (i < args.size()) {
                        args[i].Assign();
                        env.getLocal(i) = args[i];
                    } else {
                        env.getLocal(i) = 0;
                    }
                }

                for (auto& statement : func.body) {
                    FlowStatus status= env.execute(statement.get(), env);

                    if (status.signal == FlowSignal::Return) {
                        env.popLocalStack();
                        return status.returnValue;
                    }
                }
                env.popLocalStack();
                return NumberNullValue;
            }
        }
        return NumberNullValue;
    }
    // -------------------------------------------------------------------------
    // Events
    // -------------------------------------------------------------------------
    void RegisterScriptEvent( Environment* envPtr, ScriptEvent& event,
                              const std::string& funcName, const std::vector<std::string>& parameters
                              , const std::string& desc )
    {
        if (!envPtr) return;
        event.envPtr = envPtr;
        event.sf =  DreiZehn::FunctionMap::RegisterScriptFunctionStub(funcName,parameters);
        event.desc = desc;
    }

    ScriptFunction* RegisterScriptFunctionStub(const std::string& funcName, const std::vector<std::string>& parameters ) {
        U32 symId = SymbolTable::insert(funcName);
        RegisteredScriptFunctions[symId] =  ScriptFunction(symId,{parameters});
        RegisteredScriptFunctions[symId].localVarCount = (U32)parameters.size();
        return &RegisteredScriptFunctions[symId];
    }

    // -------------------------------------------------------------------------
    Value FireScriptEvent( Environment& env,const ScriptEvent& event, ValueVector arguments) {
        if (!event.sf || !event.envPtr) {
            Tools::errorf("FireScriptEvent - Init first - function not found!");
            return NaNValue;
        }
        if (event.envPtr->getFatalError()) [[unlikely]] {
            return NaNValue;
        }

        return FunctionMap::CallScriptFunction(*event.envPtr, event.sf, arguments);

    }
    // -------------------------------------------------------------------------
    //
    // -------------------------------------------------------------------------
    bool ValidateLambda( const Value& arg, size_t minParams, const char* usageMsg, FunctionMap::ScriptFunction*& outSf)
    {
        if (!arg.isFunctionId()) [[unlikely]] {
            Tools::errorf("%s\n", usageMsg);
            return false;
        }
        outSf = FunctionMap::GetScriptFunction(arg.asFunctionId());
        if (!outSf) [[unlikely]] {
            Tools::errorf("Invalid Function.\n");
            return false;
        }
        if (outSf->parameterNames.size() < minParams) [[unlikely]] {
            Tools::errorf("Lambda-Function must have at least %zu parameter(s).\n%s\n", minParams, usageMsg);
            return false;
        }
        return true;
    }

}
