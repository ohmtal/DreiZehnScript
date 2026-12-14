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
        freeBuffer();
    }

    void PixelBufferObject::initBuffer(int w, int h) {
        if (mBuffer.buffer) freeBuffer();
        mBuffer.width = w;
        mBuffer.height = h;
        mBuffer.buffer = new uint32_t[w * h]();
    }

    void PixelBufferObject::freeBuffer() {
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


    uint32_t PixelBufferObject::pbSetData(TypedRangeSpan<uint32_t, 4,256> args) {
        if (!mBuffer.buffer ) return false;
        uint32_t buffercount = mBuffer.width * mBuffer.height;
        uint32_t argscount = args.size();
        if (argscount > buffercount) argscount = buffercount;
        for (uint32_t i = 0 ; i < argscount; i++) {
            mBuffer.buffer[i] = args[i];
        }
        return argscount;
    }
    PixelBufferObject* PixelBufferObject::rot90() {
        if (!mBuffer.buffer) return nullptr;

        PixelBufferObject* obj = new PixelBufferObject( mBuffer.width, mBuffer.height);
        rotate90_clockwise(mBuffer, obj->mBuffer);
        return obj;
    }
    PixelBufferObject* PixelBufferObject::rotFree(float angle){
        if (!mBuffer.buffer) return nullptr;
        PixelBufferObject* obj = new PixelBufferObject( mBuffer.width, mBuffer.height);
        rotate_arbitrary(mBuffer, obj->mBuffer, angle);
        return obj;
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
        RegisterAutoMethod(TypePixelBuffer, "setData",&PixelBufferObject::pbSetData,{},"create a small image with parameter");
        RegisterAutoMethod(TypePixelBuffer, "cloneRotate90",&PixelBufferObject::rot90,{},"rotate the current image clockwise 90° and return the new image.");
        RegisterAutoMethod(TypePixelBuffer, "cloneRotateFree",&PixelBufferObject::rotFree,{},"rotate the current image by angle and return the new image.");



        RegisterAutoField(TypePixelBuffer, "width",&PixelBufferObject::mBuffer,&pixel_buffer::width,true);
        RegisterAutoField(TypePixelBuffer, "height",&PixelBufferObject::mBuffer,&pixel_buffer::height,true);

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
