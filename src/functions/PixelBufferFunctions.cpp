//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// PixelBuffer Functions
// this is currently used by Fenster ->drawBuffer but can be used for
// other libs supporting pixels too ;)
//-----------------------------------------------------------------------------
#include "PixelBufferFunctions.h"
#include "templates/Trampolin.h"

// =============================================================================
// --- PixelBufferObject ---
// =============================================================================

namespace DreiZehn {

    PixelBufferObject::~PixelBufferObject() {
        if (mBuffer.buffer) {
            delete[] mBuffer.buffer;
            mBuffer.buffer = nullptr;
        }
    }

    uint32_t PixelBufferObject::setGet(uint32_t index,TypedRangeArray<Value,0,1>args){
        if ( args.size() > 0 ) {
            U32 color = args[0].getUInt();
            if (!mBuffer.setAt(index, color)) return false;
            return color;
        }
        U32 resultColor = 0;
        if (!mBuffer.getAt(index, resultColor)) return false;
        return resultColor;
    }
    bool PixelBufferObject::clear(uint32_t color) {
        if (!mBuffer.buffer  ) {
            return false;
        }
        std::fill_n(mBuffer.buffer, mBuffer.width * mBuffer.height, color);
        return true;
    }

    void PixelBufferObject::RegisterSymbols() {
        static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;

        RegisterAutoMethod(TypePixelBuffer, "setPixel",&PixelBufferObject::mBuffer, &pixel_buffer::set,{},"Set a pixel at x,y with color");
        RegisterAutoMethod(TypePixelBuffer, "setPixelAt",&PixelBufferObject::mBuffer, &pixel_buffer::setAt,{},"Set a pixel at index with color");
        RegisterAutoMethod(TypePixelBuffer, "pixel",&PixelBufferObject::setGet,{},"get and optional set a pixel at index with color");
        RegisterAutoMethod(TypePixelBuffer, "clear",&PixelBufferObject::clear,std::make_tuple(0xFFFFFFFF),"clear the buffer with color");

        clearProp = ValueObjectProperty("clear", 0,1
        , "clear the buffer with a color. @params [uint color] default COLOR_WHITE "
        , TypePixelBuffer);

        lineProp = ValueObjectProperty("line", 5,5
        , "flood fill at point. @param int x0 int y0 int x1 int y1 uint color"
        , TypePixelBuffer);

        rectProp = ValueObjectProperty("rect", 5,5
        , "flood fill at point. @param int x int y int width int height uint color"
        , TypePixelBuffer);

        circleProp = ValueObjectProperty("circle", 4,4
        , "flood fill at point. @param int x int y int radius uint color"
        , TypePixelBuffer);

        fillProp = ValueObjectProperty("fill", 4,4
        , "flood fill at point. @param int x int y uint oldcolor uint color"
        , TypePixelBuffer);

        textProp = ValueObjectProperty("text", 5,5
        , "print a text, @param int x int y string text int scale uint color"
        , TypePixelBuffer);

        sleepProp = ValueObjectProperty("sleep", 1,1
        , "sleep for x ms , @param int ms", TypePixelBuffer);

        exportProp = ValueObjectProperty("export", 1,1
        , "export the picture to file, @param filename", TypePixelBuffer);

        printProp = ValueObjectProperty("print", 0,0
        , "print all pixels as hex numbers", TypePixelBuffer);

        setDataProp = ValueObjectProperty("setData", 1,65536
        , "read number params to set the pixels (max: 65536 == 256*256)", TypePixelBuffer);

        saveProp = ValueObjectProperty("save", 1,1
        , "save buffer to tga file format. Usage: ->save filename", TypePixelBuffer);

        loadProp = ValueObjectProperty("load", 1,1
        , "load buffer from tga file format. Usage: ->load filename", TypePixelBuffer);

        cloneRotate90Prop=ValueObjectProperty("cloneRotate90", 0,0
        , "clone the current buffer and return it rotated 90 degree blockwise", TypePixelBuffer);

        cloneRotateFreeProp=ValueObjectProperty("cloneRotateFree", 1,1
        , "clone the current buffer and return it rotated  degree ", TypePixelBuffer);

        widthProp     = ValueObjectProperty("width","readonly", TypePixelBuffer);
        heightProp    = ValueObjectProperty("height","readonly", TypePixelBuffer);


    }

    // -------------------------------------------------------------------------
    inline bool PixelBufferObject::onGetField(uint32_t fieldSymbolId, Value& ret) {

        if ( widthProp.matchField(fieldSymbolId)) {
            ret = Value(static_cast<int32_t>(mBuffer.width));
            return true;
        }
        else
        if ( heightProp.matchField(fieldSymbolId)) {
            ret = Value(static_cast<int32_t>(mBuffer.height));
            return true;
        }

        return ValueObject::onGetField(fieldSymbolId, ret);
    }
            // -------------------------------------------------------------------------
    inline bool PixelBufferObject::onSetField(uint32_t fieldSymbolId, const Value& value) {
        // Read-Only!
        if ( widthProp.matchField(fieldSymbolId)) {
            return false;
        }
        else
        if ( heightProp.matchField(fieldSymbolId)) {
            return false;
        }

        return ValueObject::onSetField(fieldSymbolId, value);
    }
    // -------------------------------------------------------------------------
    inline bool PixelBufferObject::onMethodCall(Environment& env, uint32_t methodId, ValueSpan args, Value& ret) {
        if (!mBuffer.buffer ) {
            return true;
        }


        // // ------- setPixel
        // if (setPixelProp.matchMethod( methodId , args) == 1) {
        //     int32_t x = args[0].getUInt();
        //     int32_t y = args[1].getUInt();
        //
        //     uint32_t color = args[2].getUInt();
        //
        //     mBuffer.set(x,y,color);
        //     return true;
        // }
        // // ------- setPixel
        // else if (setPixelAtProp.matchMethod( methodId , args) == 1) {
        //     int32_t index = args[0].getUInt();
        //     uint32_t color = args[1].getUInt();
        //     mBuffer.setAt(index,color);
        //     return true;
        // }
        // ------- pixel
        // else if (pixelProp.matchMethod( methodId , args) == 1) {
        //     U32 index = args[0].getInt();
        //     if ( args.size() > 0 ) {
        //         U32 color = args[1].getUInt();
        //         if (!mBuffer.setAt(index, color)) return false;
        //         ret = args[1];
        //         return true;
        //     }
        //     U32 resultColor = 0;
        //     if (!mBuffer.getAt(index, resultColor)) return false;
        //     ret = Value(resultColor);
        //     return true;
        // }
        // // ------- clear
        // else if (clearProp.matchMethod( methodId , args) == 1) {
        //     if (!mBuffer.buffer  ) {
        //         ret = NumberNullValue;
        //         return true;
        //     }
        //     uint32_t color = 0xFFFFFFFF;
        //     if (args.size() > 0) {
        //         color = args[0].getUInt();
        //     }
        //     std::fill_n(mBuffer.buffer, mBuffer.width * mBuffer.height, color);
        //     return true;
        // }
        // ------- line
        else if (lineProp.matchMethod( methodId , args) == 1) {
            line(&mBuffer, args[0].getInt(), args[1].getInt(), args[2].getInt(), args[3].getInt(),args[4].getUInt());
            return true;
        }
        // ------- rect
        else if (rectProp.matchMethod( methodId , args) == 1) {
            int x = args[0].getInt();
            int y = args[1].getInt();
            int w = args[2].getInt();
            int h = args[3].getInt();
            uint32_t c = args[4].getUInt();

            rect(&mBuffer, x,y,w,h,c);
            return true;
        }
        // ------- circle
        else if (circleProp.matchMethod( methodId , args) == 1) {
            circle(&mBuffer, args[0].getInt(), args[1].getInt(), args[2].getInt(), args[3].getUInt());
            return true;
        }
        // ------- fill
        else if (fillProp.matchMethod( methodId , args) == 1) {
            fill(&mBuffer, args[0].getInt(), args[1].getInt(), args[2].getUInt(), args[3].getUInt());
            return true;
        }
        // ------- text
        else if (textProp.matchMethod( methodId , args) == 1) {
            text(&mBuffer,
                                    args[0].getInt(), args[1].getInt(),
                                    args[2].getStringRef().c_str(),
                                    args[3].getInt(), args[4].getUInt());
            return true;
        }
        // ------- export
        else if (exportProp.matchMethod( methodId , args) == 1) {

            std::string filename = args[0].getStringRef().c_str();
            save_to_bmp(args[0].getStringRef().c_str(), &mBuffer);
            return true;
        }
        // ------- print
        else if (printProp.matchMethod( methodId , args) == 1) {
            if (!mBuffer.buffer) return false;
            uint32_t count = mBuffer.width * mBuffer.height;
            for (uint32_t i = 0 ; i < count; i++) {
                Tools::printf("%#x ",mBuffer.buffer[i]);
            }
            Tools::printf("\n");
            return true;
        }
        // ------- setData
        else if (setDataProp.matchMethod( methodId , args) == 1) {
            if (!mBuffer.buffer) return false;

            uint32_t buffercount = mBuffer.width * mBuffer.height;
            uint32_t argscount = args.size();
            if (argscount > buffercount) argscount = buffercount;
            for (uint32_t i = 0 ; i < argscount; i++) {
                mBuffer.buffer[i] = args[i].getUInt();
            }
            ret = Value(argscount);
            return true;
        }

        // ------- save (tga)
        else if (saveProp.matchMethod( methodId , args) == 1) {
            if (!mBuffer.buffer) return false;

            if (!args[0].isString()) {
                ret = NumberNullValue;
                return true;
            }

            ret = Value(save_to_tga(args[0].getStringRef().c_str(), mBuffer));

            return true;
        }
        // ------- load (tga)
        else if (loadProp.matchMethod( methodId , args) == 1) {
            if (!mBuffer.buffer) return false;

            if (!args[0].isString()) {
                ret = NumberNullValue;
                return true;
            }

            ret = Value(load_from_tga(args[0].getStringRef().c_str(), mBuffer));

            return true;
        }
        // ------- clone Rotate
        else if (cloneRotate90Prop.matchMethod( methodId , args) == 1) {
            if (!mBuffer.buffer) return false;

            PixelBufferObject* obj = new PixelBufferObject( mBuffer.width, mBuffer.height);
            rotate90_clockwise(mBuffer, obj->mBuffer);
            ret = Value(obj);

            return true;
        }

        else if (cloneRotateFreeProp.matchMethod( methodId , args) == 1) {
            if (!mBuffer.buffer) return false;

            float angle = args[0].getFloat();
            PixelBufferObject* obj = new PixelBufferObject( mBuffer.width, mBuffer.height);
            rotate_arbitrary(mBuffer, obj->mBuffer, angle);
            ret = Value(obj);

            return true;


            return ValueObject::onMethodCall(env,methodId, args, ret);
        }


        return ValueObject::onMethodCall(env,methodId, args, ret);
    }


// -------------------------------------------------------------------------
void RegisterPixelBufferFunctions(Environment& env) {
    static bool registered = false; if (registered) return; registered = true;
    using namespace FunctionMap;


        // ======================= PIXEL BUFFER ==============================
        PixelBufferObject::RegisterSymbols();
        RegisterFunction("PixelBuffer::new", [](ValueSpan args, Value& ret) -> bool {

            if (args.size() !=2 || !args[0].isInt() || !args[1].isInt()) {
                Tools::errorf("Usage: PixelBuffer:new  width height\n");
                return false;
            }

            PixelBufferObject* b = new PixelBufferObject(args[0].asInt(), args[1].asInt());

            ret = Value(b);
            return true;
        }, "Return a new PixelBuffer Object. PixelBuffer:new  width height ");
}
} //namespace DreiZehn
