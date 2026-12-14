//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Fenster Commands
// NOTE: Require PixelBuffer!
// NOTE! Modified fenster.h!
//      - I had to remove const int width and height in fenster.h!
//      - added X11 wmDeleteMessage message so my prog does not crash when
//        Window is closed.
//-----------------------------------------------------------------------------
// #pragma once
#include <stdio.h>
#include <stdint.h>
#include <cstring>

#include <fstream>
#include <cstdint>

#include "src/core/FunctionMap.h"
#include "src/Globals.h"

#include "addons/PixelBuffer/PixelBufferFunctions.h"
#include "addons/PixelBuffer/PixelBuffer.h"
#include "core/Value.h"

#include "templates/Trampolin.h"

namespace DreiZehn::Fenster {
    #include "fenster/fenster.h"

     // ------------------------------------------------------------------------
     void draw_scaled_pixel(struct fenster *f, int x, int y, int scale, uint32_t color) {
         for (int dy = 0; dy < scale; dy++) {
             for (int dx = 0; dx < scale; dx++) {
                 int screen_x = x * scale + dx;
                 int screen_y = y * scale + dy;

                 if (screen_x >= 0 && screen_x < f->width && screen_y >= 0 && screen_y < f->height) {
                     f->buf[screen_y * f->width + screen_x] = color;
                 }
             }
         }
     }
     // ------------------------------------------------------------------------
     void scale_buffer_to_window(struct fenster *f, uint32_t *src_buf, uint32_t src_w, uint32_t src_h) {
         if (!f || !f->buf || !src_buf || f->width == 0 || f->height == 0) return;

         uint64_t step_x = (static_cast<uint64_t>(src_w) << 16) / f->width;
         uint64_t step_y = (static_cast<uint64_t>(src_h) << 16) / f->height;

         uint32_t* dest_ptr = f->buf;
         uint64_t fp_y = 0;

         for (uint32_t y = 0; y < f->height; y++) {
             uint32_t src_y = fp_y >> 16;
             uint32_t* src_row_ptr = &src_buf[src_y * src_w];

             uint64_t fp_x = 0;
             for (uint32_t x = 0; x < f->width; x++) {
                 uint32_t src_x = fp_x >> 16;
                 *dest_ptr++ = src_row_ptr[src_x];
                 fp_x += step_x;
             }
             fp_y += step_y;
         }
     }


     void scale_buffer_to_window(struct fenster *f,pixel_buffer *pb) {
            scale_buffer_to_window(f,pb->buffer, pb->width, pb->height);
     }

    // ------------------------------------------------------------------------


}


// =============================================================================
// --- FensterObject ---
// =============================================================================

namespace DreiZehn {
    using namespace DreiZehn::Fenster;
    inline const int TypeFensterObject = RegisterUserObjectType("Fenster");
    // ......................... FensterObject

    struct FensterObject : public PixelBufferObject {
        struct fenster mFenster = {0};
        float mScale = 1.0;
        int64_t mLastTime = 0;
        double  mFrameTime = 0.0;

        void Draw() {
            if (!mFenster.buf || !mBuffer.buffer ) {
                return;
            }
            scale_buffer_to_window(&mFenster, &mBuffer );
        }

        inline bool isA(int type) override {
            return (type==0 || type==TypeFensterObject || type == TypePixelBuffer);
        }



        FensterObject(const char* title, int w, int h, float scale) : PixelBufferObject(w,h,TypeFensterObject) {
            mFenster.title = title;
            if (scale < 0.f) scale = 1.f;
            mFenster.width =  (int)(w * scale);
            mFenster.height = (int)(h * scale);
            mScale = scale;
            mFenster.buf = new uint32_t[mFenster.width * mFenster.height]();
            fenster_open(&mFenster);
            mLastTime = fenster_time();
        }

        void unloadBuffers() {
            if (mFenster.buf) {
                fenster_close(&mFenster);
                delete[] mFenster.buf;
                mFenster.buf = nullptr;
            }
            freeBuffer();
        }

        ~FensterObject() {
            unloadBuffers();
        }
        // ---------------------------------------------------------------------
        // Input
        // ---------------------------------------------------------------------
        int getMouseX() const { return static_cast<int>(mFenster.x / mScale); }
        int getMouseY() const { return static_cast<int>(mFenster.y / mScale); }
        int getMouseDown() const { return mFenster.mouse; }
        int getKeymod() const { return mFenster.mod; }
        bool isKeyDown(int keyCode) {
            if (keyCode >= 0 && keyCode < 256) {
                int pressed = mFenster.keys[keyCode];
                return (pressed != 0);
            }
            return false;
        }
        // ---------------------------------------------------------------------
        // Window
        // ---------------------------------------------------------------------
        bool doLoop() {
            Draw();
            int result = fenster_loop(&mFenster);

            static int64_t elapsed = 0;
            elapsed = fenster_time() - mLastTime;
            if (elapsed < 16) {
                fenster_sleep(16 - elapsed);
            }
            mLastTime = fenster_time();

            return (result == 0);
        }

        void doSleep(int ms) {
            fenster_sleep(ms);
        }
        double getTime() {return fenster_time();}
        const char* getTitle() {return mFenster.title;}
        int getHeight() {return mBuffer.height;}
        int getWidth() {return mBuffer.width;}
        // ---------------------------------------------------------------------
        bool drawBuffer(int x, int y,PixelBufferObject* pb) {
            if (!pb || !pb->mBuffer.buffer) return false;
            mBuffer.blit(x,y,pb->mBuffer);
            return true;
        }
        // ---------------------------------------------------------------------

        static void RegisterSymbols() {
            static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return;mSymbolsLoaded = true;

            // Register Parent Functions with own id!
            RegisterAutoMethod(TypeFensterObject, "setPixel",&FensterObject::mBuffer, &pixel_buffer::set,{},"Set a pixel at x,y with color");
            RegisterAutoMethod(TypeFensterObject, "setPixelAt",&FensterObject::mBuffer, &pixel_buffer::setAt,{},"Set a pixel at index with color");
            RegisterAutoMethod(TypeFensterObject, "pixel",&FensterObject::setGet,{},"get and optional set a pixel at index with color");
            RegisterAutoMethod(TypeFensterObject, "clear",&FensterObject::clear,std::make_tuple(0xFFFFFFFF),"clear the buffer with color");
            RegisterAutoMethod(TypeFensterObject, "line",&FensterObject::pbLine,std::make_tuple(0xFFFFFFFF),"draw a line");
            RegisterAutoMethod(TypeFensterObject, "rect",&FensterObject::pbRect,std::make_tuple(0xFFFFFFFF),"draw a rect");
            RegisterAutoMethod(TypeFensterObject, "circle",&FensterObject::pbCircle,std::make_tuple(0xFFFFFFFF),"draw a circle");
            RegisterAutoMethod(TypeFensterObject, "fill",&FensterObject::pbFill,{},"flood fill at position from old color to new color");
            RegisterAutoMethod(TypeFensterObject, "text",&FensterObject::pbText,std::make_tuple(1,0xFFFFFFFF),"draw text");
            RegisterAutoMethod(TypeFensterObject, "export",&FensterObject::pbToBmp,{},"save as bitmap");
            RegisterAutoMethod(TypeFensterObject, "print",&FensterObject::print,{},"print data (handle with care)");
            RegisterAutoMethod(TypeFensterObject, "save",&FensterObject::pbToTga,{},"save as uncompressed tga file.");
            RegisterAutoMethod(TypeFensterObject, "load",&FensterObject::pbFromTga,{},"load uncompressed tga file.");
            RegisterAutoMethod(TypeFensterObject, "setData",&FensterObject::pbSetData,{},"create a small image with parameter");
            RegisterAutoMethod(TypeFensterObject, "cloneRotate90",&FensterObject::rot90,{},"rotate the current image clockwise 90° and return the new image.");
            RegisterAutoMethod(TypeFensterObject, "cloneRotateFree",&FensterObject::rotFree,{},"rotate the current image by angle and return the new image.");

            // ------
            RegisterAutoMethod(TypeFensterObject, "getTitle", &FensterObject::getTitle,{},"get the window title");
            RegisterAutoMethod(TypeFensterObject, "loop", &FensterObject::doLoop,{},"run the main loop with rendering");
            RegisterAutoMethod(TypeFensterObject, "close", &FensterObject::unloadBuffers,{},"close the window");
            RegisterAutoMethod(TypeFensterObject, "sleep", &FensterObject::doSleep, {},"sleep for ms.");
            RegisterAutoMethod(TypeFensterObject, "drawBuffer", &FensterObject::drawBuffer,{},"blit a pixel buffer objext at postion");

            RegisterAutoMethod(TypeFensterObject, "getWidth",&FensterObject::getWidth, {},"get the window with");
            RegisterAutoMethod(TypeFensterObject, "getHeight",&FensterObject::getHeight, {},"get the window height");
            RegisterAutoMethod(TypeFensterObject, "getTime",&FensterObject::getTime, {},"get the time");

            RegisterAutoMethod(TypeFensterObject, "getMouseX", &FensterObject::getMouseX,{},"get mouse X positon");
            RegisterAutoMethod(TypeFensterObject, "getMouseY", &FensterObject::getMouseY,{},"get mouse X positon");
            RegisterAutoMethod(TypeFensterObject, "getMouseDown", &FensterObject::getMouseDown,{},"get mouse X positon");
            RegisterAutoMethod(TypeFensterObject, "isKeyDown", &FensterObject::isKeyDown,{},"get a key is down");
            RegisterAutoMethod(TypeFensterObject, "getKeymod", &FensterObject::getKeymod,{},"get: mod is 4 bits mask, ctrl=1, shift=2, alt=4, meta=8");

        }
        // -------------------------------------------------------------------------
    }; //  struct FensterObject

    // -------------------------------------------------------------------------
    void RegisterFensterFunctions(Environment& env) {
        static bool registered = false; if (registered) return; registered = true;

        // requires PixelBuffer
        RegisterPixelBufferFunctions(env);

        using namespace FunctionMap;

        // --- most used KEY CODES ----
        // A-Z  (ASCII 65 - 90)
        for (int i = 65; i <= 90; i++) {
            char name[8];
            sprintf(name, "KEY_%C", (char)i);
            RegisterConstants(name, Value(i));
        }

        // 0 - 0(ASCII 48 - 57)
        for (int i = 48; i <= 57; i++) {
            char name[8];
            sprintf(name, "KEY_%C", (char)i);
            RegisterConstants(name, Value(i));
        }
        //
        RegisterConstants("KEY_ESC",       Value(27));
        RegisterConstants("KEY_SPACE",     Value(32));
        RegisterConstants("KEY_BACKSPACE", Value(8));
        RegisterConstants("KEY_TAB",       Value(9));
        RegisterConstants("KEY_ENTER",     Value(10)); // or 13

        RegisterConstants("KEY_UP",        Value(17));
        RegisterConstants("KEY_DOWN",      Value(18));
        RegisterConstants("KEY_LEFT",      Value(20));
        RegisterConstants("KEY_RIGHT",     Value(19));


        // --- colors ----
        RegisterConstants("COLOR_BLACK",   Value(0xFF000000));
        RegisterConstants("COLOR_WHITE",   Value(0xFFFFFFFF));
        RegisterConstants("COLOR_RED",     Value(0xFFFF0000));
        RegisterConstants("COLOR_GREEN",   Value(0xFF00FF00));
        RegisterConstants("COLOR_BLUE",    Value(0xFF0000FF));

        RegisterConstants("COLOR_YELLOW",  Value(0xFFFFFF00));
        RegisterConstants("COLOR_MAGENTA", Value(0xFFFF00FF));
        RegisterConstants("COLOR_CYAN",    Value(0xFF00FFFF));

        RegisterConstants("COLOR_GRAY",    Value(0xFF808080));
        RegisterConstants("COLOR_DARKGRAY",Value(0xFF333333));
        RegisterConstants("COLOR_ORANGE",  Value(0xFFFFA500));


        // --------------------
        FensterObject::RegisterSymbols();
        // --------------------


        RegisterFunction("Fenster::new", [](std::span<Value> args, Value& ret) -> bool {

            if (args.size() < 4 || !args[0].isString()
                || !args[1].isNumber() || !args[2].isNumber() || !args[3].isNumber()) {
                Tools::errorf("Usage: Fenster:new \"Window Title\" width height float scale\n");
                return false;
            }
            FensterObject* f = new FensterObject(args[0].getStringRef().c_str(),
                                args[1].getInt(), args[2].getInt(), args[3].getFloat());

            ret = Value(f);
            return true;
        }, "Retrun a new Fenster object: Fenster:new \"Window Title\" width height float scale");

         RegisterFunction("Fenster::color", [](std::span<Value> args, Value& ret) -> bool {

             if (args.size() < 3 ) {
                 Tools::errorf("Usage: Fenster:color int r int g int b [int a]\n");
                 return false;
             }

             uint8_t r = static_cast<uint8_t>(args[0].getInt());
             uint8_t g = static_cast<uint8_t>(args[1].getInt());
             uint8_t b = static_cast<uint8_t>(args[2].getInt());
             uint8_t a;

             if (args.size() < 4) a = 255;
             else a = static_cast<uint8_t>(args[3].getInt());

             // Format: 0xAARRGGBB
             uint32_t color = (static_cast<uint32_t>(a) << 24) |
             (static_cast<uint32_t>(r) << 16) |
             (static_cast<uint32_t>(g) << 8)  |
             (static_cast<uint32_t>(b));

             ret = Value(color);
             return true;
         }, "Convert r g b [a] into a integer. Format: 0xAARRGGBB");


    }
    IMPLEMENT_CLASS(FensterObject, TypeFensterObject)
} //namespace
