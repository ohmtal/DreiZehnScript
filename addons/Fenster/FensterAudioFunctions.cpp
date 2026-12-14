//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Fenster Commands
// NOTE! Modified fenster.h!
//      - I had to remove const int width and height in fenster.h!
//      - added X11 wmDeleteMessage message so my prog does not crash when
//        Window is closed.
//-----------------------------------------------------------------------------
// #pragma once

#include <stdio.h>
#include <stdint.h>

#include <vector>

#include "src/core/FunctionMap.h"
#include "src/Globals.h"

#include "templates/Trampolin.h"



namespace DreiZehn::Fenster {
#if defined(_WIN32)
    #ifdef PlaySound
    #undef PlaySound
    #endif
#endif

#include "fenster/fenster_audio.h"
}

// =============================================================================
// --- FensterAudioObject ---
// =============================================================================

namespace DreiZehn {
    using namespace DreiZehn::Fenster;

    const int TypeFensterAudioObject = RegisterUserObjectType("FensterAudio");

    struct FensterAudioObject : public ValueObject {
        struct fenster_audio mFensterAudio = {0};
        float mAudioBuffer[FENSTER_AUDIO_BUFSZ];
        bool mClosed = false;



        FensterAudioObject() : ValueObject(TypeFensterAudioObject) {
            fenster_audio_open(&mFensterAudio);
            mClosed = false;
        }

        ~FensterAudioObject() {
            if  (!mClosed) {
                fenster_audio_close(&mFensterAudio);
                mClosed = true;
            }
        }

         static void RegisterSymbols() {
            static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;
            // Methods
            RegisterAutoMethod(TypeFensterAudioObject, "close", &FensterAudioObject::doClose);
            RegisterAutoMethod(TypeFensterAudioObject, "write", &FensterAudioObject::doWrite);
            RegisterAutoMethod(TypeFensterAudioObject, "set", &FensterAudioObject::doSet);
            RegisterAutoMethod(TypeFensterAudioObject, "get", &FensterAudioObject::doGet);
            RegisterAutoMethod(TypeFensterAudioObject, "getAvail", &FensterAudioObject::getAvail);
            RegisterAutoMethod(TypeFensterAudioObject, "getSampleRate", &FensterAudioObject::getSampleRate);
        }
        // -------------------------------------------------------------------------
        // ------- close
        void doClose() {
            if (!mClosed) {
                fenster_audio_close(&mFensterAudio);
                mClosed = true;
            }
        }
        // ------- write
        bool doWrite(size_t n)  {
            if (mClosed) return false;
            size_t avail = fenster_audio_available(&mFensterAudio);
            if (n > avail) {
                Tools::errorf("FensterAudioObject->write buffer overflow! n=%zu avail=%zu \n", n, avail);
                return false;
            }
            fenster_audio_write(&mFensterAudio, mAudioBuffer,n);
            return true;
        }
                // ------- set
        bool doSet(uint32_t n,float f){
            if (mClosed) return false;
            if (n >= FENSTER_AUDIO_BUFSZ) {
                Tools::errorf("FensterAudioObject->set buffer overflow!\n");
                return false;
            }
            mAudioBuffer[n] = f;
            return true;
        }
        // ------- get
        float doGet(uint32_t n){
            if (mClosed) return 0.f;
            if (n >= FENSTER_AUDIO_BUFSZ) {
                Tools::errorf("FensterAudioObject->set buffer overflow!");
                return 0.f;
            }
            return mAudioBuffer[n];
        }
        // ------- getAvail
        int getAvail()  {
            if (mClosed) return 0;
            return fenster_audio_available(&mFensterAudio);
        }
        // ------- getSampleRate
        int getSampleRate()  {
            return FENSTER_SAMPLE_RATE;
        }

        // -------------------------------------------------------------------------
    }; //  struct FensterAudioObject
    IMPLEMENT_CLASS(FensterAudioObject,TypeFensterAudioObject);

    // -------------------------------------------------------------------------
    void RegisterFensterAudioFunctions(Environment& env) {
        static bool registered = false; if (registered) return; registered = true;
        using namespace FunctionMap;
        // --------------------
        FensterAudioObject::RegisterSymbols();
        // --------------------
        RegisterFunction("FensterAudio::new", [](std::span<Value> args, Value& ret) -> bool {
            FensterAudioObject* fa = new FensterAudioObject();
            ret = Value(fa);
            return true;
        });

    }
} //namespace DreiZehn
