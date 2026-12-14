//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// MiniFB
// NOTE: Require PixelBuffer!
//   https://github.com/emoon/minifb
// - [X] enums register  MiniFB_enums.h
// - [ ] change window size => mfb_close / mfb_open_ex
// - [ ] mfb_set_title(window, "New Window Title"); /get
// - [ ] events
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
// #include "src/toolbox/PixelBuffer.h"
#include "core/Value.h"
#include "templates/Trampolin.h"

#include <MiniFB.h>

    #define MFB_CONST_LIST(_) \
    _(MFB_KB_KEY_ESCAPE); \
    _(MFB_KB_KEY_ENTER); \
    _(MFB_KB_KEY_TAB); \
    _(MFB_KB_KEY_BACKSPACE); \
    _(MFB_KB_KEY_INSERT); \
    _(MFB_KB_KEY_DELETE); \
    _(MFB_KB_KEY_RIGHT); \
    _(MFB_KB_KEY_LEFT); \
    _(MFB_KB_KEY_DOWN); \
    _(MFB_KB_KEY_UP); \
    _(MFB_KB_KEY_PAGE_UP); \
    _(MFB_KB_KEY_PAGE_DOWN); \
    _(MFB_KB_KEY_HOME); \
    _(MFB_KB_KEY_END); \
    _(MFB_KB_KEY_SPACE); \
    _(MFB_KB_KEY_LEFT_SHIFT); \
    _(MFB_KB_KEY_RIGHT_SHIFT); \
    _(MFB_KB_KEY_LEFT_CONTROL); \
    _(MFB_KB_KEY_RIGHT_CONTROL); \
    _(MFB_KB_KEY_LEFT_ALT); \
    _(MFB_KB_KEY_RIGHT_ALT); \
    _(MFB_KB_KEY_F1); \
    _(MFB_KB_KEY_F2); \
    _(MFB_KB_KEY_F3); \
    _(MFB_KB_KEY_F4); \
    _(MFB_KB_KEY_F5); \
    _(MFB_KB_KEY_F6); \
    _(MFB_KB_KEY_F7); \
    _(MFB_KB_KEY_F8); \
    _(MFB_KB_KEY_F9); \
    _(MFB_KB_KEY_F10); \
    _(MFB_KB_KEY_F11); \
    _(MFB_KB_KEY_F12); \
    _(MFB_MOUSE_BTN_1); \
    _(MFB_MOUSE_BTN_2); \
    _(MFB_MOUSE_BTN_3); \
    /* MODS */ \
    _(MFB_KB_MOD_SHIFT); \
    _(MFB_KB_MOD_CONTROL); \
    _(MFB_KB_MOD_ALT); \
    _(MFB_KB_MOD_SUPER); \
    _(MFB_KB_MOD_CAPS_LOCK); \
    _(MFB_KB_MOD_NUM_LOCK); \
    /* WINDOW */ \
    _(MFB_WF_RESIZABLE); \
    _(MFB_WF_FULLSCREEN); \
    _(MFB_WF_FULLSCREEN_DESKTOP); \
    _(MFB_WF_BORDERLESS); \
    _(MFB_WF_ALWAYS_ON_TOP); \
    /* STATE results: */ \
    _(MFB_STATE_OK); \
    _(MFB_STATE_EXIT); \
    _(MFB_STATE_INVALID_WINDOW); \
    _(MFB_STATE_INVALID_BUFFER); \
    _(MFB_STATE_INTERNAL_ERROR); \
    /* stretch mode: */ \
    _(MFB_STRETCH_NEAREST); \
    _(MFB_STRETCH_BILINEAR); \
    /* mouse: */ \
    _(MFB_MOUSE_BTN_0); \
    _(MFB_MOUSE_BTN_1); \
    _(MFB_MOUSE_BTN_2); \
    _(MFB_MOUSE_BTN_3); \
    _(MFB_MOUSE_BTN_4); \
    _(MFB_MOUSE_BTN_5); \
    _(MFB_MOUSE_BTN_6); \
    _(MFB_MOUSE_BTN_7); \
    _(MFB_MOUSE_LEFT); \
    _(MFB_MOUSE_RIGHT); \
    _(MFB_MOUSE_MIDDLE); \


// =============================================================================
// --- MiniFBObject ---
// =============================================================================
namespace DreiZehn
{
    inline const int TypeMiniFBObject = RegisterUserObjectType("MiniFB");
    // ......................... MiniFBObject

    struct MiniFBObject : public PixelBufferObject {
        struct mfb_window *mWindow = nullptr;
        mfb_update_state mState;
        size_t mPixelCount;

        MiniFBObject(const char* title, U32 bufferW, U32 bufferH,
                     U32 WindowW, U32 WindowH, U32 flags)
                    : PixelBufferObject(bufferW,bufferH, TypeMiniFBObject) {

            mWindow = mfb_open_ex(title, WindowW, WindowH, flags);
            if (!mWindow) {
                mState = MFB_STATE_INVALID_WINDOW;
                return;
            } ;
            mPixelCount = bufferW * bufferH;
            if (!mBuffer.buffer) {
                mState = MFB_STATE_INVALID_BUFFER;
                return ;
            }
        }

        void unloadBuffers() {
            if (mWindow) {
                mfb_close(mWindow);
                mWindow = nullptr;
            }
            freeBuffer();
        }

        ~MiniFBObject() {
            unloadBuffers();
            mWindow = nullptr;
        }
        // ---------------------------------------------------------------------
        // Input
        // ---------------------------------------------------------------------
        S32 getMouseX() const {
            U32 win_w = mfb_get_window_width(mWindow);
            if (win_w == 0 || mBuffer.width == 0) {
                return 0;
            }
            S32 win_x = mfb_get_mouse_x(mWindow);
            S32 px = (win_x * static_cast<S32>(mBuffer.width)) / static_cast<S32>(win_w);
            if (px < 0) px = 0;
            else if (px >= static_cast<S32>(mBuffer.width)) px = static_cast<S32>(mBuffer.width) - 1;
            return px;
        }
        S32 getMouseY() const {
            U32 win_h = mfb_get_window_height(mWindow);
            if (win_h == 0 || mBuffer.height == 0) {
                return 0;
            }
            S32 win_y = mfb_get_mouse_y(mWindow);
            S32 py = (win_y * static_cast<S32>(mBuffer.height)) / static_cast<S32>(win_h);
            if (py < 0) py = 0;
            else if (py >= static_cast<S32>(mBuffer.height)) py = static_cast<S32>(mBuffer.height) - 1;
            return py;
        }
        U8 getMouseDown(U8 button = MFB_MOUSE_BTN_1) const {
            if (button > MFB_MOUSE_BTN_7) return 0;
            const U8* buttons = mfb_get_mouse_button_buffer(mWindow);
            return (buttons ? buttons[button] : static_cast<U8>(0));
        }
        U8 isKeyDown(int keyCode) {
            if (keyCode >= 0 && keyCode < 256) {
                const uint8_t *keys = mfb_get_key_buffer(mWindow);
                return(keys[keyCode]);
            }
            return false;
        }
        // ---------------------------------------------------------------------
        // Window
        // ---------------------------------------------------------------------
        S32 doLoop() {
            if ( !mBuffer.buffer ) return (S32)MFB_STATE_INVALID_BUFFER;
            if (!mfb_wait_sync(mWindow) ) {
                mState = MFB_STATE_EXIT;
                return (static_cast<int32_t>(mState));
            }
            mState =  mfb_update_ex(mWindow, mBuffer.buffer
            , mBuffer.width, mBuffer.height);

            return (static_cast<int32_t>(mState));
        }

        // const char* getTitle() {return ...;}
        int getHeight() {return mBuffer.height;}
        int getWidth() {return mBuffer.width;}
        // ---------------------------------------------------------------------
        bool drawBuffer(int x, int y,PixelBufferObject* pb) {
            if (!pb || !pb->mBuffer.buffer) return false;
            mBuffer.blit(x,y,pb->mBuffer);
            return true;
        }
        // ---------------------------------------------------------------------
        // NOTE: do NOT forget isA :P
        // ---------------------------------------------------------------------
        inline bool isA(int type) override {
            return (type==0 || type==TypeMiniFBObject || type == TypePixelBuffer);
        }


        static void RegisterSymbols() {
            static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;

            // Register Parent Functions with own id!
            RegisterAutoMethod(TypeMiniFBObject, "setPixel",&MiniFBObject::mBuffer, &pixel_buffer::set,{},"Set a pixel at x,y with color");
            RegisterAutoMethod(TypeMiniFBObject, "setPixelAt",&MiniFBObject::mBuffer, &pixel_buffer::setAt,{},"Set a pixel at index with color");
            RegisterAutoMethod(TypeMiniFBObject, "pixel",&MiniFBObject::setGet,{},"get and optional set a pixel at index with color");
            RegisterAutoMethod(TypeMiniFBObject, "clear",&MiniFBObject::clear,std::make_tuple(0xFFFFFFFF),"clear the buffer with color");
            RegisterAutoMethod(TypeMiniFBObject, "line",&MiniFBObject::pbLine,std::make_tuple(0xFFFFFFFF),"draw a line");
            RegisterAutoMethod(TypeMiniFBObject, "rect",&MiniFBObject::pbRect,std::make_tuple(0xFFFFFFFF),"draw a rect");
            RegisterAutoMethod(TypeMiniFBObject, "circle",&MiniFBObject::pbCircle,std::make_tuple(0xFFFFFFFF),"draw a circle");
            RegisterAutoMethod(TypeMiniFBObject, "fill",&MiniFBObject::pbFill,{},"flood fill at position from old color to new color");
            RegisterAutoMethod(TypeMiniFBObject, "text",&MiniFBObject::pbText,std::make_tuple(1,0xFFFFFFFF),"draw text");
            RegisterAutoMethod(TypeMiniFBObject, "export",&MiniFBObject::pbToBmp,{},"save as bitmap");
            RegisterAutoMethod(TypeMiniFBObject, "print",&MiniFBObject::print,{},"print data (handle with care)");
            RegisterAutoMethod(TypeMiniFBObject, "save",&MiniFBObject::pbToTga,{},"save as uncompressed tga file.");
            RegisterAutoMethod(TypeMiniFBObject, "load",&MiniFBObject::pbFromTga,{},"load uncompressed tga file.");
            RegisterAutoMethod(TypeMiniFBObject, "setData",&MiniFBObject::pbSetData,{},"create a small image with parameter");
            RegisterAutoMethod(TypeMiniFBObject, "cloneRotate90",&MiniFBObject::rot90,{},"rotate the current image clockwise 90° and return the new image.");
            RegisterAutoMethod(TypeMiniFBObject, "cloneRotateFree",&MiniFBObject::rotFree,{},"rotate the current image by angle and return the new image.");


            // ------
            // TODO RegisterAutoMethod(TypeMiniFBObject, "getTitle", &MiniFBObject::getTitle,{},"get the window title");
            RegisterAutoMethod(TypeMiniFBObject, "loop", &MiniFBObject::doLoop,{},"run the main loop with rendering");
            RegisterAutoMethod(TypeMiniFBObject, "close", &MiniFBObject::unloadBuffers,{},"close the window");
            RegisterAutoMethod(TypeMiniFBObject, "drawBuffer", &MiniFBObject::drawBuffer,{},"blit a pixel buffer objext at postion");

            RegisterAutoMethod(TypeMiniFBObject, "getWidth",&MiniFBObject::getWidth, {},"get the window with");
            RegisterAutoMethod(TypeMiniFBObject, "getHeight",&MiniFBObject::getHeight, {},"get the window height");

            RegisterAutoMethod(TypeMiniFBObject, "getMouseX", &MiniFBObject::getMouseX,{},"get mouse X positon");
            RegisterAutoMethod(TypeMiniFBObject, "getMouseY", &MiniFBObject::getMouseY,{},"get mouse X positon");
            RegisterAutoMethod(TypeMiniFBObject, "getMouseDown", &MiniFBObject::getMouseDown,std::make_tuple(MFB_MOUSE_BTN_1),"get mouse button down");
            RegisterAutoMethod(TypeMiniFBObject, "isKeyDown", &MiniFBObject::isKeyDown,{},"get a key is down");



        }
        // -------------------------------------------------------------------------
        // // // bool onMethodCall(Environment& env,uint32_t methodId, std::span<Value> args, Value& ret) override {
        // // //     if ( !mBuffer.buffer ) {
        // // //         Tools::errorf("MiniFB Object is closed! Method: %s ignored.\n", SymbolTable::getName(methodId).c_str());
        // // //         return true; // return false says method not found!
        // // //     }
        // // //     print();
        // // //     return true;
        // // //
        // // // };
    // // //         // // ------- loop
    // // //         // if (loopProp.matchMethod( methodId , args) == 1) {
    // // //         //
    // // //         //     if (!mfb_wait_sync(mWindow) ) {
    // // //         //         mState = MFB_STATE_EXIT;
    // // //         //         ret = Value(static_cast<int32_t>(mState));
    // // //         //         return true;
    // // //         //     }
    // // //         //     mState =  mfb_update_ex(mWindow, mBuffer.buffer
    // // //         //         , mBuffer.width, mBuffer.height);
    // // //         //
    // // //         //     ret = Value(static_cast<int32_t>(mState));
    // // //         //     return true;
    // // //         // }
    // // //         // // // ------- setPixel
    // // //         // // else if (setPixelProp.matchMethod( methodId , args) == 1) {
    // // //         // //     int32_t x = args[0].getInt();
    // // //         // //     int32_t y = args[1].getInt();
    // // //         // //
    // // //         // //     uint32_t color = args[2].getUInt();
    // // //         // //
    // // //         // //     if (x >= 0 && x < mBuffer.width && y >= 0 && y < mBuffer.height) {
    // // //         // //         mBuffer.set(x,y,color);
    // // //         // //     }
    // // //         // //     return true;
    // // //         // // }
    // // //         // // // ------- pixel
    // // //         // // else if (pixelProp.matchMethod( methodId , args) == 1) {
    // // //         // //     U32 index = args[0].getInt();
    // // //         // //     if ( args.size() > 0 ) {
    // // //         // //         U32 color = args[1].getUInt();
    // // //         // //         if (!mBuffer.setAt(index, color)) return false;
    // // //         // //         ret = args[1];
    // // //         // //         return true;
    // // //         // //     }
    // // //         // //     U32 resultColor = 0;
    // // //         // //     if (!mBuffer.getAt(index, resultColor)) return false;
    // // //         // //     ret = Value(resultColor);
    // // //         // //     return true;
    // // //         // // }
    // // //         // // ------- isKeyDown
    // // //         // else if (isKeyDownProp.matchMethod( methodId , args) == 1) {
    // // //         //
    // // //         //     int32_t keyCode = args[0].getInt();
    // // //         //
    // // //         //     if (keyCode >= 0 && keyCode < 256) {
    // // //         //         const uint8_t *keys = mfb_get_key_buffer(mWindow);
    // // //         //         ret = Value(keys[keyCode]);
    // // //         //         return true;
    // // //         //     }
    // // //         //     ret = NumberNullValue;
    // // //         //     return true;
    // // //         // }
    // // //         // // ------- close
    // // //         // else if (closeProp.matchMethod( methodId , args) == 1) {
    // // //         //     unloadBuffers();
    // // //         //     ret = Value(1);
    // // //         //     return true;
    // // //         // }
    // // //         //
    // // //         // else
    // // //         // // // ------- clear
    // // //         // // if (clearProp.matchMethod( methodId , args) == 1) {
    // // //         // //     if (!mBuffer.buffer  ) {
    // // //         // //         ret = NumberNullValue;
    // // //         // //         return true;
    // // //         // //     }
    // // //         // //     uint32_t color = 0xFFFFFFFF;
    // // //         // //     if (args.size() > 0) {
    // // //         // //         color = args[0].getUInt();
    // // //         // //     }
    // // //         // //     std::fill_n(mBuffer.buffer, mBuffer.width * mBuffer.height, color);
    // // //         // //     return true;
    // // //         // // }
    // // //         // // else
    // // //         // // // ------- line
    // // //         // // if (lineProp.matchMethod( methodId , args) == 1) {
    // // //         // //     line(&mBuffer, args[0].getInt(), args[1].getInt(), args[2].getInt(), args[3].getInt(),args[4].getUInt());
    // // //         // //     return true;
    // // //         // // }
    // // //         // // else
    // // //         // // // ------- rect
    // // //         // // if (rectProp.matchMethod( methodId , args) == 1) {
    // // //         // //     int x = args[0].getInt(); if (x < 0) {
    // // //         // //         return true; //no error message here!
    // // //         // //     }
    // // //         // //     int y = args[1].getInt(); if (y < 0) {
    // // //         // //         return true; //no error message here!
    // // //         // //     }
    // // //         // //     int w = args[2].getInt(); if (w < 0 || x+w > mBuffer.width) {
    // // //         // //         return false;
    // // //         // //     }
    // // //         // //     int h = args[3].getInt(); if (h < 0 || y+h > mBuffer.height) {
    // // //         // //         return false;
    // // //         // //     }
    // // //         // //     uint32_t c = args[4].getUInt();
    // // //         // //
    // // //         // //     rect(&mBuffer, x,y,w,h,c);
    // // //         // //     return true;
    // // //         // // }
    // // //         // // else
    // // //         // // // ------- circle
    // // //         // // if (circleProp.matchMethod( methodId , args) == 1) {
    // // //         // //     circle(&mBuffer, args[0].getInt(), args[1].getInt(), args[2].getInt(), args[3].getUInt());
    // // //         // //     return true;
    // // //         // // }
    // // //         // // else
    // // //         // // // ------- fill
    // // //         // // if (fillProp.matchMethod( methodId , args) == 1) {
    // // //         // //     fill(&mBuffer, args[0].getInt(), args[1].getInt(), args[2].getUInt(), args[3].getUInt());
    // // //         // //     return true;
    // // //         // // }
    // // //         // // else
    // // //         // // // ------- text
    // // //         // // if (textProp.matchMethod( methodId , args) == 1) {
    // // //         // //     text(&mBuffer,
    // // //         // //                          args[0].getInt(), args[1].getInt(),
    // // //         // //                          args[2].getStringRef().c_str(),
    // // //         // //                          args[3].getInt(), args[4].getUInt());
    // // //         // //     return true;
    // // //         // // }
    // // //         // TODO ?
    // // //         // else
    // // //         // // ------- sleep
    // // //         // if (sleepProp.matchMethod( methodId , args) == 1) {
    // // //         //     fenster_sleep(static_cast<int64_t>(args[0].getDouble()));
    // // //         //     return true;
    // // //         // }
    // // //         // else
    // // //         // // // ------- export
    // // //         // // else if (exportProp.matchMethod( methodId , args) == 1) {
    // // //         // //     save_to_bmp(args[0].getStringRef().c_str(), &mBuffer);
    // // //         // //     return true;
    // // //         // // }
    // // //         // ------- drawBufferProp
    // // //         // // else if (drawBufferProp.matchMethod( methodId , args) == 1) {
    // // //         // //     if (!args[2].isObjectPointer()) return false;
    // // //         // //     //FIXME check it's pixelbuffer and static_cast
    // // //         // //     PixelBufferObject* pb = dynamic_cast<PixelBufferObject*>(args[2].asPointerObject());
    // // //         // //     if (!pb) return false;
    // // //         // //     int x = args[0].getInt();
    // // //         // //     int y = args[1].getInt();
    // // //         // //
    // // //         // //     mBuffer.blit(x,y,pb->mBuffer);
    // // //         // //
    // // //         // //     return true;
    // // //         // // }
    // // //
    // // // //TODO ?!
    // // //         // // no parameter can use matchField
    // // //         // if (titleProp.matchField( methodId)) {
    // // //         //     ret = Value(std::string(mFenster.title));
    // // //         //     return true;
    // // //         // }
    // // //         // else if (mouseXProp.matchField(methodId)) {
    // // //         //     U32 win_w = mfb_get_window_width(mWindow);
    // // //         //     if (win_w == 0 || mBuffer.width == 0) {
    // // //         //         ret = Value(static_cast<S32>(0));
    // // //         //         return true;
    // // //         //     }
    // // //         //     S32 win_x = mfb_get_mouse_x(mWindow);
    // // //         //     S32 px = (win_x * static_cast<S32>(mBuffer.width)) / static_cast<S32>(win_w);
    // // //         //     if (px < 0) px = 0;
    // // //         //     else if (px >= static_cast<S32>(mBuffer.width)) px = static_cast<S32>(mBuffer.width) - 1;
    // // //         //     ret = Value(px);
    // // //         //     return true;
    // // //         // }
    // // //         // else if (mouseYProp.matchField(methodId)) {
    // // //         //     U32 win_h = mfb_get_window_height(mWindow);
    // // //         //     if (win_h == 0 || mBuffer.height == 0) {
    // // //         //         ret = Value(static_cast<S32>(0));
    // // //         //         return true;
    // // //         //     }
    // // //         //     S32 win_y = mfb_get_mouse_y(mWindow);
    // // //         //     S32 py = (win_y * static_cast<S32>(mBuffer.height)) / static_cast<S32>(win_h);
    // // //         //     if (py < 0) py = 0;
    // // //         //     else if (py >= static_cast<S32>(mBuffer.height)) py = static_cast<S32>(mBuffer.height) - 1;
    // // //         //     ret = Value(py);
    // // //         //     return true;
    // // //         // }
    // // //         // else if (mouseDownProp.matchField(methodId)) {
    // // //         //     U8 button = MFB_MOUSE_BTN_1; // Default: Linke Maustaste
    // // //         //     if (args.size() > 0) {
    // // //         //         U32 raw = args[0].getUInt();
    // // //         //         if (raw >= MFB_MOUSE_BTN_1 && raw <= MFB_MOUSE_BTN_7) {
    // // //         //             button = static_cast<U8>(raw);
    // // //         //         }
    // // //         //     }
    // // //         //     const U8* buttons = mfb_get_mouse_button_buffer(mWindow);
    // // //         //     ret = Value(buttons ? buttons[button] : static_cast<U8>(0));
    // // //         //     return true;
    // // //         // }
    // // //         else if ( widthProp.matchField(methodId)) {
    // // //             ret = Value(static_cast<int32_t>(mBuffer.width));
    // // //             return true;
    // // //         }
    // // //         else if ( heightProp.matchField(methodId)) {
    // // //             ret = Value(static_cast<int32_t>(mBuffer.height));
    // // //             return true;
    // // //         }
    // // //
    // // //         return ValueObject::onMethodCall(env,methodId, args, ret);
    // // //     }
        // -------------------------------------------------------------------------
    }; //  struct

    IMPLEMENT_CLASS(MiniFBObject,TypeMiniFBObject);

    // -------------------------------------------------------------------------
    void RegisterMiniFBFunctions(Environment& env) {
        static bool registered = false; if (registered) return; registered = true;

        // requires PixelBuffer
        RegisterPixelBufferFunctions(env);

        using namespace FunctionMap;

//NOTE USING THE STUFF FROM Fenter here ... TODO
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


        MFB_CONST_LIST(REGISTER_CONST);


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
        MiniFBObject::RegisterSymbols();
        // --------------------


        RegisterFunction("MiniFB::new", [](std::span<Value> args, Value& ret) -> bool {

            if (args.size() < 4 || !args[0].isString()
                || !args[1].isNumber() || !args[2].isNumber() || !args[3].isNumber()) {
                Tools::errorf("Usage: Fenster:new \"Window Title\" width height [scale] [flags]\n");
                return false;
            }

            U32 W = args[1].getUInt();
            U32 H = args[2].getUInt();
            U32 WinW = W;
            U32 WinH = H;
            if (args.size() > 3) {
                F32 scale = args[3].getFloat();
                WinW = static_cast<U32>(W * scale);
                WinH = static_cast<U32>(H * scale);
            }
            U32 flags = MFB_WF_RESIZABLE;
            if (args.size() > 4) flags = args[4].getUInt();

            MiniFBObject* fb = new MiniFBObject(args[0].getStringRef().c_str(),
                                W,H,WinW,WinH, flags);

            ret = Value(fb);
            return true;
        }, "Retrun a new MiniFB object: MiniFB:new \"Window Title\" width height [scale] [flags]");

         RegisterFunction("MiniFB::color", [](std::span<Value> args, Value& ret) -> bool {

             if (args.size() < 3 ) {
                 Tools::errorf("Usage: MiniFB:color int r int g int b [int a]\n");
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
         }, "Convert r g b [a] into a unsigned integer. Format: 0xAARRGGBB");


    }
} //namespace DreiZehn::Fenster
