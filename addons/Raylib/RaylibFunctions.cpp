//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Raylib Function - Initial - i work also on a auto generator.
//                           - autogen miss the structs inside stucts do far
//-----------------------------------------------------------------------------
// #pragma once
#include <stdio.h>
#include <stdint.h>

#include <vector>

#include "src/core/engineApi.h"
#include "src/Globals.h"

namespace DreiZehn {
    #include "raylib-6.0/src/raylib.h"

    IMPLEMENT_STRUCT(Color);
    // -------------------------------------------------------------------------
    void RegisterRaylibFunctions(Environment& env) {
        static bool registered = false;
        if (registered) return;
        registered = true;

        using namespace FunctionMap;

        REGISTER_STRUCT(Color)
        .addField("r", &Color::r)
        .addField("g", &Color::g)
        .addField("b", &Color::b)
        .addField("a", &Color::a);

        RegisterConstants("rl::RAYLIB_VERSION", Value(std::string(RAYLIB_VERSION)));
        RegisterConstants("rl::DEG2RAD", Value((double)(PI/180.0f)));

        // i rarely use it and for debugging i need me printgc without this ;)
        // REGISTER_AUTO_CONST(LIGHTGRAY);
        // REGISTER_AUTO_CONST(GRAY);
        // REGISTER_AUTO_CONST(DARKGRAY);
        // REGISTER_AUTO_CONST(YELLOW);
        // REGISTER_AUTO_CONST(GOLD);
        // REGISTER_AUTO_CONST(ORANGE);
        // REGISTER_AUTO_CONST(PINK);
        // REGISTER_AUTO_CONST(RED);
        // REGISTER_AUTO_CONST(MAROON);
        // REGISTER_AUTO_CONST(GREEN);
        // REGISTER_AUTO_CONST(LIME);
        // REGISTER_AUTO_CONST(DARKGREEN);
        // REGISTER_AUTO_CONST(SKYBLUE);
        // REGISTER_AUTO_CONST(BLUE);
        // REGISTER_AUTO_CONST(DARKBLUE);
        // REGISTER_AUTO_CONST(PURPLE);
        // REGISTER_AUTO_CONST(VIOLET);
        // REGISTER_AUTO_CONST(DARKPURPLE);
        // REGISTER_AUTO_CONST(BEIGE);
        // REGISTER_AUTO_CONST(BROWN);
        // REGISTER_AUTO_CONST(DARKBROWN);
        // REGISTER_AUTO_CONST(BLACK);
        // REGISTER_AUTO_CONST(BLACK);
        // REGISTER_AUTO_CONST(BLANK);
        // REGISTER_AUTO_CONST(MAGENTA);
        // REGISTER_AUTO_CONST(RAYWHITE);


        RegisterAutoFunction("rl::Color", [](U8 r,U8 g,U8 b,U8 a) -> Color {
            return Color(r,g,b,a);
        });

        RegisterFunction("rl::InitWindow", [](std::span<Value> args, Value& ret) -> bool {
            if (args.size() != 3) {
                Tools::errorf("Usage:raylib::InitWindow int width int height string title\n");
                ret = NumberNullValue;
                return false;
            }
            InitWindow(args[0].getInt(),args[1].getInt(), args[2].getStringRef().c_str());
            ret = Value(1);
            return true;
        });

        RegisterFunction("rl::SetTargetFPS", [](std::span<Value> args, Value& ret) -> bool {
            if (args.size() != 1) {
                Tools::errorf("Usage: raylib::SetTargetFPS(int fps)\n");
                return false;
            }

            int arg_fps = (int)args[0].getDouble();
            SetTargetFPS(arg_fps);
            ret = Value(1.0);
            return true;
        });

        RegisterFunction("rl::GetFrameTime", [](std::span<Value> args, Value& ret) -> bool {
            if (args.size() != 0) {
                Tools::errorf("Usage: raylib::GetFrameTime()\n");
                return false;
            }

            float c_res = GetFrameTime();
            ret = Value((double)c_res);
            return true;
        });

        RegisterFunction("rl::WindowShouldClose", [](std::span<Value> args, Value& ret) -> bool {
            if (args.size() != 0) {
                Tools::errorf("Usage: raylib::WindowShouldClose()\n");
                return false;
            }

            bool c_res = WindowShouldClose();
            ret = Value((double)c_res);
            return true;
        });

        RegisterAutoFunction("rl::ClearBackground", [](const Color& col) -> void {
            ClearBackground(col);
        });


        RegisterAutoFunction("rl::DrawText", [](const char* caption, int x, int y, int fontSize, const Color& col) -> void {
            DrawText(caption, x, y, fontSize, col);
        });

        RegisterFunction("rl::BeginDrawing", [](std::span<Value> args, Value& ret) -> bool {
            if (args.size() != 0) {
                Tools::errorf("Usage: raylib::BeginDrawing()\n");
                return false;
            }

            BeginDrawing();
            ret = Value(1.0);
            return true;
        });

        RegisterFunction("rl::EndDrawing", [](std::span<Value> args, Value& ret) -> bool {
            if (args.size() != 0) {
                Tools::errorf("Usage: raylib::EndDrawing()\n");
                return false;
            }

            EndDrawing();
            ret = Value(1.0);
            return true;
        });

        RegisterFunction("rl::CloseWindow", [](std::span<Value> args, Value& ret) -> bool {
            if (args.size() != 0) {
                Tools::errorf("Usage: raylib::CloseWindow()\n");
                return false;
            }

            CloseWindow();
            ret = Value(1.0);
            return true;
        });

        RegisterFunction("rl::MeasureText", [](std::span<Value> args, Value& ret) -> bool {
            if (args.size() != 2) {
                Tools::errorf("Usage: raylib::MeasureText(const char * text, int fontSize)\n");
                return false;
            }

            const char* arg_text = args[0].getStringRef().c_str();
            int arg_fontSize = (int)args[1].getDouble();
            int c_res = MeasureText(arg_text, arg_fontSize);
            ret = Value((double)c_res);
            return true;
        });

        RegisterFunction("rl::DrawFPS", [](std::span<Value> args, Value& ret) -> bool {
            if (args.size() != 2) {
                Tools::errorf("Usage: raylib::DrawFPS(int posX, int posY)\n");
                return false;
            }

            int arg_posX = (int)args[0].getDouble();
            int arg_posY = (int)args[1].getDouble();
            DrawFPS(arg_posX, arg_posY);
            ret = Value(1.0);
            return true;
        });

    }
} //namespace DreiZehn
