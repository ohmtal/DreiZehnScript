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

    IMPLEMENT_STRUCT(Vector3); // Vector3, 3 components
    IMPLEMENT_STRUCT(AutomationEvent); // Automation event
    IMPLEMENT_STRUCT(AutomationEventList); // Automation event list
    IMPLEMENT_STRUCT(Music); // Music, audio stream, anything longer than ~10 seconds should be streamed
    IMPLEMENT_STRUCT(AudioStream); // AudioStream, custom audio stream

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

        REGISTER_STRUCT_NAMED_CTOR(Vector3,"rl::Vector3")
        .addField("x",&Vector3::x) // (float) Vector x component
        .addField("y",&Vector3::y) // (float) Vector y component
        .addField("z",&Vector3::z) // (float) Vector z component
        ;
        RegisterAutoFunction("rl::DrawEllipse",&DrawEllipse,{},"Draw ellipse");

        // REGISTER_STRUCT_NAMED(AutomationEvent,"rl::AutomationEvent")
        // .addField("frame",&AutomationEvent::frame) // (unsigned int) Event frame
        // .addField("type",&AutomationEvent::type) // (unsigned int) Event type (AutomationEventType)
        // .addField("params",&AutomationEvent::params) // (int[4]) Event parameters (if required)
        // ;
        //
        // REGISTER_STRUCT_NAMED(AutomationEventList,"rl::AutomationEventList")
        // .addField("capacity",&AutomationEventList::capacity) // (unsigned int) Events max entries (MAX_AUTOMATION_EVENTS)
        // .addField("count",&AutomationEventList::count) // (unsigned int) Events entries count
        // .addField("events",&AutomationEventList::events) // (AutomationEvent *) Events entries
        // ;


        REGISTER_STRUCT_NAMED_CTOR(Music,"rl::Music")
        .addField("stream",&Music::stream) // (AudioStream) Audio stream
        .addField("frameCount",&Music::frameCount) // (unsigned int) Total number of frames (considering channels)
        .addField("looping",&Music::looping) // (bool) Music looping enable
        .addField("ctxType",&Music::ctxType) // (int) Type of music context (audio filetype)
        .addField("ctxData",&Music::ctxData) // (void *) Audio context data, depends on type
        ;


     RegisterAutoConstant("rl::RAYLIB_VERSION_MAJOR",6); //(INT)
     RegisterAutoConstant("rl::RAYLIB_VERSION_MINOR",0); //(INT)
     RegisterAutoConstant("rl::RAYLIB_VERSION_PATCH",0); //(INT)
     RegisterAutoConstant("rl::RAYLIB_VERSION","6.0"); //(STRING)
     RegisterAutoConstant("rl::PI",3.14159265358979323846); //(FLOAT)
     RegisterAutoConstant("rl::DEG2RAD",(PI/180.0f)); //(FLOAT_MATH)
     RegisterAutoConstant("rl::RAD2DEG",(180.0f/PI)); //(FLOAT_MATH)
     RegisterAutoConstant("rl::LIGHTGRAY",CLITERAL(Color){ 200, 200, 200, 255 }); //(COLOR) Light Gray
     RegisterAutoConstant("rl::GRAY",CLITERAL(Color){ 130, 130, 130, 255 }); //(COLOR) Gray
     RegisterAutoConstant("rl::DARKGRAY",CLITERAL(Color){ 80, 80, 80, 255 }); //(COLOR) Dark Gray
     RegisterAutoConstant("rl::YELLOW",CLITERAL(Color){ 253, 249, 0, 255 }); //(COLOR) Yellow
     RegisterAutoConstant("rl::GOLD",CLITERAL(Color){ 255, 203, 0, 255 }); //(COLOR) Gold
     RegisterAutoConstant("rl::ORANGE",CLITERAL(Color){ 255, 161, 0, 255 }); //(COLOR) Orange
     RegisterAutoConstant("rl::PINK",CLITERAL(Color){ 255, 109, 194, 255 }); //(COLOR) Pink
     RegisterAutoConstant("rl::RED",CLITERAL(Color){ 230, 41, 55, 255 }); //(COLOR) Red
     RegisterAutoConstant("rl::MAROON",CLITERAL(Color){ 190, 33, 55, 255 }); //(COLOR) Maroon
     RegisterAutoConstant("rl::GREEN",CLITERAL(Color){ 0, 228, 48, 255 }); //(COLOR) Green
     RegisterAutoConstant("rl::LIME",CLITERAL(Color){ 0, 158, 47, 255 }); //(COLOR) Lime
     RegisterAutoConstant("rl::DARKGREEN",CLITERAL(Color){ 0, 117, 44, 255 }); //(COLOR) Dark Green
     RegisterAutoConstant("rl::SKYBLUE",CLITERAL(Color){ 102, 191, 255, 255 }); //(COLOR) Sky Blue
     RegisterAutoConstant("rl::BLUE",CLITERAL(Color){ 0, 121, 241, 255 }); //(COLOR) Blue
     RegisterAutoConstant("rl::DARKBLUE",CLITERAL(Color){ 0, 82, 172, 255 }); //(COLOR) Dark Blue
     RegisterAutoConstant("rl::PURPLE",CLITERAL(Color){ 200, 122, 255, 255 }); //(COLOR) Purple
     RegisterAutoConstant("rl::VIOLET",CLITERAL(Color){ 135, 60, 190, 255 }); //(COLOR) Violet
     RegisterAutoConstant("rl::DARKPURPLE",CLITERAL(Color){ 112, 31, 126, 255 }); //(COLOR) Dark Purple
     RegisterAutoConstant("rl::BEIGE",CLITERAL(Color){ 211, 176, 131, 255 }); //(COLOR) Beige
     RegisterAutoConstant("rl::BROWN",CLITERAL(Color){ 127, 106, 79, 255 }); //(COLOR) Brown
     RegisterAutoConstant("rl::DARKBROWN",CLITERAL(Color){ 76, 63, 47, 255 }); //(COLOR) Dark Brown
     RegisterAutoConstant("rl::WHITE",CLITERAL(Color){ 255, 255, 255, 255 }); //(COLOR) White
     RegisterAutoConstant("rl::BLACK",CLITERAL(Color){ 0, 0, 0, 255 }); //(COLOR) Black
     RegisterAutoConstant("rl::BLANK",CLITERAL(Color){ 0, 0, 0, 0 }); //(COLOR) Blank (Transparent)
     RegisterAutoConstant("rl::MAGENTA",CLITERAL(Color){ 255, 0, 255, 255 }); //(COLOR) Magenta
     RegisterAutoConstant("rl::RAYWHITE",CLITERAL(Color){ 245, 245, 245, 255 }); //(COLOR) My own White (raylib logo)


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
