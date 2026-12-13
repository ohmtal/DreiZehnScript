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
        inline static ValueObjectProperty  setPixelProp, setPixelAtProp, pixelProp;
        inline static ValueObjectProperty clearProp, lineProp;
        inline static ValueObjectProperty rectProp, circleProp, fillProp;
        inline static ValueObjectProperty textProp, sleepProp, exportProp;
        inline static ValueObjectProperty printProp, setDataProp, saveProp, loadProp;
        inline static ValueObjectProperty cloneRotate90Prop, cloneRotateFreeProp;

        // properties
        inline static ValueObjectProperty widthProp, heightProp;

        PixelBufferObject(int w, int h) : ValueObject(TypePixelBuffer){
            mBuffer.width = w;
            mBuffer.height = h;
            mBuffer.buffer = new uint32_t[w * h]();
        }
        ~PixelBufferObject();
        static void RegisterSymbols();
        bool onGetField(uint32_t fieldSymbolId, Value& ret) override;
        bool onSetField(uint32_t fieldSymbolId, const Value& value) override;
        bool onMethodCall(Environment& env, uint32_t methodId, ValueSpan args, Value& ret) override;

    private:
        uint32_t setGet(uint32_t index,TypedRangeArray<Value,0,1> args);
        bool clear(uint32_t color);
    };
    IMPLEMENT_CLASS(PixelBufferObject, TypePixelBuffer);
    // -------------------------------------------------------------------------
    void RegisterPixelBufferFunctions(Environment& env);
} //namespace DreiZehn
