//-----------------------------------------------------------------------------
// Copyright (c) 2012 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// DreiZehn MiniFB Implementation with Console
//-----------------------------------------------------------------------------
#define DREIZEHN_LINENOISE
#ifdef DREIZEHN_LINENOISE
    #include "addons/cpp-linenoise/linenoise.hpp"
    #ifdef _WIN32
    #include <conio.h>
    #else
    #include <sys/select.h>
    #include <unistd.h>
    #endif
#endif

#include <vector>
#include <iostream>
#include <sstream>
#include <string>


#include "DreiZehn.h"
#include "ScriptLoader.h"

#include "addons/minifb/MinifbFunctions.h"
#include "addons/Miniaudio/MiniAudioFunctions.h"


#ifdef DREIZEHN_LINENOISE
static std::string hints_callback(
    const char* input,
    int& color,
    bool& bold
) {
    const std::string prefix = input ? input : "";
    if (prefix.empty()) {
        return "";
    }

    for (const auto& [key, value] : DreiZehn::FunctionMap::RegisteredFunctions) {
        const std::string name = SymbolTable::getName(key);

        if (name.compare(0, prefix.size(), prefix) == 0) {
            color = 35;
            bold = false;

            return name.substr(prefix.size());
        }
    }

    return "";
}

static void completion_callback(
    const char* input,
    std::vector<std::string>& completions
) {
    const std::string prefix = input ? input : "";

    for (const auto& [key, value] : DreiZehn::FunctionMap::RegisteredFunctions) {
        const std::string name = SymbolTable::getName(key);

        if (name.compare(0, prefix.size(), prefix) == 0) {
            completions.push_back(name);
        }
    }
}


bool read_line_nonblocking(const char* prompt, std::string& line) {
    static linenoise::EditState st;
    static bool is_initialized = false;

    if (!is_initialized) {
        linenoise::EditStart(st, prompt);
        is_initialized = true;
    }

    bool has_input = false;
    #ifdef _WIN32
    has_input = _kbhit();
    #else
    fd_set readfds;
    struct timeval tv = {0, 0};
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    has_input = (select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv) > 0);
    #endif

    if (!has_input) {
        return false;
    }

    auto status = linenoise::EditFeed(st, line);

    if (status == linenoise::EditStatus::More) {
        return false;
    }

    linenoise::EditStop(st);
    is_initialized = false;

    return (status == linenoise::EditStatus::Done);
}
#endif

bool ConsoleCall(DreiZehn::Environment& env) {
#ifdef DREIZEHN_LINENOISE
    static std::string line;

    if (read_line_nonblocking("> ", line)) {
        if (line == "exit" || line == "quit") return false;

        if (!line.empty()) {
            linenoise::AddHistory(line.c_str());
        }

        std::stringstream stream(line);
        if (DreiZehn::Globals::ByteCodeMode) {
            DreiZehn::RunScriptStreamByteCode(stream, env, false);

        } else {
            DreiZehn::RunScriptStream(stream, env);
        }
    }
#endif
    return true;
}

// bool ConsoleCall(DreiZehn::Environment& env) {
//     static std::string line;
//     if (read_line_nonblocking("> ", line )) {
//         if (line == "exit") return false;
//         if (line == "quit") return false;
//
//         std::stringstream stream(line);
//         DreiZehn::RunScriptStream(stream, env);
//     }
//     return true;
// }

// -------------------------------------------------------------------------
int main(int argc, char* argv[]) {
    using namespace DreiZehn;

    Environment env;
    Init(env, argc, argv);



    FunctionMap::ModuleRegistry::LoadAll(env);
    RegisterMiniFBFunctions(env);
    RegisterMiniAudioFunctions(env);

    OnBreath = [&env]() -> bool {
        return ConsoleCall(env);
    };

    int minargs = 1;
    for (int i = 1; i < argc; i++) {
        std::string strArg = argv[i];
        if (strArg == "-ip") {
            Globals::ByteCodeMode = false;
            minargs++;
            break;
        } else if (strArg == "-bc") {
            Globals::ByteCodeMode = true;
            minargs++;
            break;
        }
    }


    if (argc > minargs) {

        std::string scriptPath = argv[minargs];

        bool success = RunScriptFile(scriptPath, env, Globals::ByteCodeMode);

        ShutDown();
        return success ? 0 : 1;

    }
    // -------------------------------------------------------------------------
    // Console Mode
    // -------------------------------------------------------------------------
#ifdef DREIZEHN_LINENOISE
    std::string line;

    linenoise::SetCompletionCallback(completion_callback);
    linenoise::SetHintsCallback(hints_callback);

    Tools::printf(">> DreiZehn [%s]. Console ready .. type quit or exit to escape <<\n", Globals::ByteCodeMode ? "Bytecode" : "Interpreter");
    while (true) {

        if (!ConsoleCall(env)) break;
        Tools::sleep(16);

    }
#endif

    ShutDown();
    return 0;
}
