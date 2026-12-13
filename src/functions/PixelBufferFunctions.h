//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// PixelBuffer Functions
// this is currently used by Fenster ->drawBuffer but can be used for
// other libs supporting pixels too ;)
//-----------------------------------------------------------------------------
#pragma once
#include <stdio.h>
#include <stdint.h>
#include <cstring>

#include <fstream>
#include <cstdint>

#include "core/FunctionMap.h"
#include "Globals.h"

#include "toolbox/PixelBuffer.h"
#include "templates/Trampolin.h"


// =============================================================================
// --- PixelBufferObject ---
// =============================================================================

namespace DreiZehn {
    using namespace PixelBuffer;
    inline const int TypePixelBuffer = RegisterUserObjectType("PixelBuffer");


    // ......................... PixelBuffer
    struct PixelBufferObject: ValueObject {
        pixel_buffer mBuffer;

        // Methods
        inline static ValueObjectProperty setDataProp;
        inline static ValueObjectProperty cloneRotate90Prop, cloneRotateFreeProp;


        PixelBufferObject(int w, int h) : ValueObject(TypePixelBuffer){
            mBuffer.width = w;
            mBuffer.height = h;
            mBuffer.buffer = new uint32_t[w * h]();
        }
        ~PixelBufferObject();

        static void RegisterSymbols();
        static PixelBufferObject* Construct(uint32_t width, uint32_t heigth);

        bool onMethodCall(Environment& env, uint32_t methodId, ValueSpan args, Value& ret) override;

    protected:
        uint32_t setGet(uint32_t index,TypedRangeArray<Value,0,1> args);
        bool clear(uint32_t color);
        bool pbLine(uint32_t x1,uint32_t y1,uint32_t x2,uint32_t y2,uint32_t color);
        bool pbRect(uint32_t x,uint32_t y,uint32_t w,uint32_t h,uint32_t color);
        bool pbCircle(uint32_t x,uint32_t y,uint32_t r,uint32_t color);
        bool pbFill(uint32_t x,uint32_t y,uint32_t oldColor,uint32_t newColor);
        bool pbText(uint32_t x,uint32_t y,const char* caption,uint32_t scale, uint32_t color);
        bool print();
        bool pbToBmp(const char* filename);
        bool pbToTga(const char* filename);
        bool pbFromTga(const char* filename);

    };
    IMPLEMENT_CLASS(PixelBufferObject, TypePixelBuffer);
    // -------------------------------------------------------------------------
    void RegisterPixelBufferFunctions(Environment& env);
} //namespace DreiZehn
