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
    bool PixelBufferObject::pbLine(uint32_t x1,uint32_t y1,uint32_t x2,uint32_t y2,uint32_t color)
    {
        if (!mBuffer.buffer ) return false;
        line(&mBuffer,x1,y1,x2,y2,color);
        return true;
    }
    bool PixelBufferObject::pbRect(uint32_t x,uint32_t y,uint32_t w,uint32_t h,uint32_t color)
    {
        if (!mBuffer.buffer ) return false;
        rect(&mBuffer,x,y,w,h,color);
        return true;
    }
    bool PixelBufferObject::pbCircle(uint32_t x,uint32_t y,uint32_t r,uint32_t color)
    {
        if (!mBuffer.buffer ) return false;
        circle(&mBuffer,x,y,r,color);
        return true;
    }
    bool PixelBufferObject::pbFill(uint32_t x,uint32_t y,uint32_t oldColor,uint32_t newColor)
    {
        if (!mBuffer.buffer ) return false;
        fill(&mBuffer,x,y,oldColor,newColor);
        return true;
    }
    bool PixelBufferObject::pbText(uint32_t x,uint32_t y,const char* caption,
                                   uint32_t scale,uint32_t color)
    {
        if (!mBuffer.buffer ) return false;
        text(&mBuffer,x,y,caption,scale,color);
        return true;
    }
    bool PixelBufferObject::print()
    {
        if (!mBuffer.buffer ) return false;
        uint32_t count = mBuffer.width * mBuffer.height;
        for (uint32_t i = 0 ; i < count; i++) {
            Tools::printf("%#x ",mBuffer.buffer[i]);
        }
        Tools::printf("\n");
        return true;
    }

    bool PixelBufferObject::pbToBmp(const char* filename) {
        if (!mBuffer.buffer ) return false;
        return (save_to_bmp(filename, &mBuffer) == 0);
    }
    bool PixelBufferObject::pbToTga(const char* filename){
        if (!mBuffer.buffer ) return false;
        return save_to_tga(filename, mBuffer) ;

    }
    bool PixelBufferObject::pbFromTga(const char* filename){
        if (!mBuffer.buffer ) return false;
        return load_from_tga(filename, mBuffer) ;
    }

    void PixelBufferObject::RegisterSymbols() {
        static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;

        RegisterAutoFunction("PixelBuffer::new", &PixelBufferObject::Construct,{}, "Create a new Pixel buffer Object.");

        RegisterAutoMethod(TypePixelBuffer, "setPixel",&PixelBufferObject::mBuffer, &pixel_buffer::set,{},"Set a pixel at x,y with color");
        RegisterAutoMethod(TypePixelBuffer, "setPixelAt",&PixelBufferObject::mBuffer, &pixel_buffer::setAt,{},"Set a pixel at index with color");
        RegisterAutoMethod(TypePixelBuffer, "pixel",&PixelBufferObject::setGet,{},"get and optional set a pixel at index with color");
        RegisterAutoMethod(TypePixelBuffer, "clear",&PixelBufferObject::clear,std::make_tuple(0xFFFFFFFF),"clear the buffer with color");
        RegisterAutoMethod(TypePixelBuffer, "line",&PixelBufferObject::pbLine,std::make_tuple(0xFFFFFFFF),"draw a line");
        RegisterAutoMethod(TypePixelBuffer, "rect",&PixelBufferObject::pbRect,std::make_tuple(0xFFFFFFFF),"draw a rect");
        RegisterAutoMethod(TypePixelBuffer, "circle",&PixelBufferObject::pbCircle,std::make_tuple(0xFFFFFFFF),"draw a circle");
        RegisterAutoMethod(TypePixelBuffer, "fill",&PixelBufferObject::pbFill,{},"flood fill at position from old color to new color");
        RegisterAutoMethod(TypePixelBuffer, "text",&PixelBufferObject::pbText,std::make_tuple(1,0xFFFFFFFF),"draw text");
        RegisterAutoMethod(TypePixelBuffer, "export",&PixelBufferObject::pbToBmp,{},"save as bitmap");
        RegisterAutoMethod(TypePixelBuffer, "print",&PixelBufferObject::print,{},"print data (handle with care)");
        RegisterAutoMethod(TypePixelBuffer, "save",&PixelBufferObject::pbToTga,{},"save as uncompressed tga file.");
        RegisterAutoMethod(TypePixelBuffer, "load",&PixelBufferObject::pbFromTga,{},"load uncompressed tga file.");



        RegisterAutoField(TypePixelBuffer, "width",&PixelBufferObject::mBuffer,&pixel_buffer::width,true);
        RegisterAutoField(TypePixelBuffer, "height",&PixelBufferObject::mBuffer,&pixel_buffer::height,true);


        // TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO TODO
        setDataProp = ValueObjectProperty("setData", 1,65536
        , "read number params to set the pixels (max: 65536 == 256*256)", TypePixelBuffer);

        cloneRotate90Prop=ValueObjectProperty("cloneRotate90", 0,0
        , "clone the current buffer and return it rotated 90 degree blockwise", TypePixelBuffer);

        cloneRotateFreeProp=ValueObjectProperty("cloneRotateFree", 1,1
        , "clone the current buffer and return it rotated  degree ", TypePixelBuffer);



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
        // // ------- line
        // else if (lineProp.matchMethod( methodId , args) == 1) {
        //     line(&mBuffer, args[0].getInt(), args[1].getInt(), args[2].getInt(), args[3].getInt(),args[4].getUInt());
        //     return true;
        // }
        // // ------- rect
        // else if (rectProp.matchMethod( methodId , args) == 1) {
        //     int x = args[0].getInt();
        //     int y = args[1].getInt();
        //     int w = args[2].getInt();
        //     int h = args[3].getInt();
        //     uint32_t c = args[4].getUInt();
        //
        //     rect(&mBuffer, x,y,w,h,c);
        //     return true;
        // }
        // // ------- circle
        // else if (circleProp.matchMethod( methodId , args) == 1) {
        //     circle(&mBuffer, args[0].getInt(), args[1].getInt(), args[2].getInt(), args[3].getUInt());
        //     return true;
        // }
        // // ------- fill
        // else if (fillProp.matchMethod( methodId , args) == 1) {
        //     fill(&mBuffer, args[0].getInt(), args[1].getInt(), args[2].getUInt(), args[3].getUInt());
        //     return true;
        // }
        // // ------- text
        // else if (textProp.matchMethod( methodId , args) == 1) {
        //     text(&mBuffer,
        //                             args[0].getInt(), args[1].getInt(),
        //                             args[2].getStringRef().c_str(),
        //                             args[3].getInt(), args[4].getUInt());
        //     return true;
        // }
        // // ------- export
        // else if (exportProp.matchMethod( methodId , args) == 1) {
        //
        //     std::string filename = args[0].getStringRef().c_str();
        //     save_to_bmp(args[0].getStringRef().c_str(), &mBuffer);
        //     return true;
        // }
        // // ------- print
        // else if (printProp.matchMethod( methodId , args) == 1) {
        //     if (!mBuffer.buffer) return false;
        //     uint32_t count = mBuffer.width * mBuffer.height;
        //     for (uint32_t i = 0 ; i < count; i++) {
        //         Tools::printf("%#x ",mBuffer.buffer[i]);
        //     }
        //     Tools::printf("\n");
        //     return true;
        // }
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

        // // ------- save (tga)
        // else if (saveProp.matchMethod( methodId , args) == 1) {
        //     if (!mBuffer.buffer) return false;
        //
        //     if (!args[0].isString()) {
        //         ret = NumberNullValue;
        //         return true;
        //     }
        //
        //     ret = Value(save_to_tga(args[0].getStringRef().c_str(), mBuffer));
        //
        //     return true;
        // }
        // // ------- load (tga)
        // else if (loadProp.matchMethod( methodId , args) == 1) {
        //     if (!mBuffer.buffer) return false;
        //
        //     if (!args[0].isString()) {
        //         ret = NumberNullValue;
        //         return true;
        //     }
        //
        //     ret = Value(load_from_tga(args[0].getStringRef().c_str(), mBuffer));
        //
        //     return true;
        // }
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
    PixelBufferObject* PixelBufferObject::Construct(uint32_t width, uint32_t heigth) {
       return new PixelBufferObject(width,heigth);
    }
// -------------------------------------------------------------------------
void RegisterPixelBufferFunctions(Environment& env) {
    static bool registered = false; if (registered) return; registered = true;
    PixelBufferObject::RegisterSymbols();
}
} //namespace DreiZehn
