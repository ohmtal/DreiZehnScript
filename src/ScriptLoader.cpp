//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Loader
//-----------------------------------------------------------------------------
#include <fstream>
#include <istream>
#include <sstream>
#include <string>
#include <vector>

#include "Environment.h"
#include "bytecode/VM.h"
#include "toolbox/Tools.h"
#include "syntax13/Parser.h"

namespace DreiZehn {

    std::shared_ptr<BlockStatement> ParseScriptToAST(Environment& env,std::istream& stream) {
            std::ostringstream ss;
            ss << stream.rdbuf();
            std::string code = std::move(ss).str();

            Lexer lexer(code);

            auto tokens = lexer.tokenize();
            if (tokens.size() == 0) return nullptr;

            Parser parser(env,tokens, &stream);
            return  parser.parse();

    }

    // --------------------------------------------------------------------------------
    bool RunScriptStream(std::istream& stream, Environment& env) {

        auto mainProgram = ParseScriptToAST(env,stream);
        if (!mainProgram) return false;

        env.execute(mainProgram.get());

        return true;
    }

    #ifdef DREIZEHN_DEBUG
    bool PrintScriptFileAST(const std::string& filename, Environment& env) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            Tools::errorf("Script file cant be opened: %s\n", filename.c_str());
            return false;
        }
        Tools::printSeparator(80);
        Tools::printf(" --- %s --- \n",filename.c_str());
        Tools::printSeparator(80);
        auto mainProgram = ParseScriptToAST(env,file);
        if (!mainProgram) return false;
        mainProgram->print();
        Tools::printSeparator(80);
        return true;
    }
    #endif

    // --------------------------------------------------------------------------------
    bool ParseScriptFile(const std::string& filename, Environment& env) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            Tools::errorf("Script file cant be opened: %s\n", filename.c_str());
            return false;
        }
        auto mainProgram = ParseScriptToAST(env,file);
        if (!mainProgram) return false;
        return true;
    }

    // --------------------------------------------------------------------------------
    Value RunScriptStreamByteCode(std::istream& stream, Environment& env, bool resetByteCode  ) {
        env.setFatalError(false);
        auto mainProgram = ParseScriptToAST(env,stream);
        if (!mainProgram) return false;

        if (resetByteCode) env.getVM().resetChunk();
        return env.getVM().compileExec(env, mainProgram.get());

    }

    // --------------------------------------------------------------------------------
    std::shared_ptr<BlockStatement> IncludeScriptFile(Environment& env,const std::string& filename)
    {
        std::ifstream file(filename);
        if (!file.is_open()) {
            Tools::errorf("Script file cant be opened: %s\n", filename.c_str());
            return nullptr;
        }

        return ParseScriptToAST(env,file);
    }
    // --------------------------------------------------------------------------------
    bool RunScriptFile(const std::string& filename, Environment& env, bool useByteCode) {
        std::ifstream file(filename);
        env.setCurrentFilename(filename);
        if (!file.is_open()) {
            Tools::errorf("Script file cant be opened: %s\n", filename.c_str());
            return false;
        }
        if (useByteCode) {
            RunScriptStreamByteCode(file,env, false);
            return true ; //??
        }
        return RunScriptStream(file, env);
    }
}
