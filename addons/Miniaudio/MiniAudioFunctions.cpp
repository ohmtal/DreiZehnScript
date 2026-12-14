//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Mini Audio
//-----------------------------------------------------------------------------
// #pragma once

#include <stdio.h>
#include <stdint.h>
#include <vector>
#include <cstring>
#include "src/core/FunctionMap.h"
#include "src/Globals.h"
#include "templates/Trampolin.h"

//need to compile miniaudio.c but it's faster compile time
//  #define MINIAUDIO_IMPLEMENTATION
#include "miniaudio/miniaudio.h"

// =============================================================================
// --- MiniAudioObject ---
// =============================================================================

namespace DreiZehn {

    const int TypeMiniAudioCallBackObject = RegisterUserObjectType("MiniAudioCallback");

    struct MiniAudioCallBackObject : public ValueObject {
    private:
        ma_device mDevice;
        ma_pcm_rb mRingBuffer;
        std::vector<float> mAudioBuffer;
        U32 mLastRequestedAvailable = 0;
        bool mClosed = true;

        U32 mSampleRate = 44100;
        U32 mChannels = 1;
        U32 mBufferSize = 2048;


        // ------------ CALLBACK
        static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
            auto* self = static_cast<MiniAudioCallBackObject*>(pDevice->pUserData);
            U32 CHANNELS = self->mChannels;
            float* out = static_cast<float*>(pOutput);

            ma_uint32 framesToRead = frameCount;
            void* pReadBuffer;

            ma_pcm_rb_acquire_read(&self->mRingBuffer, &framesToRead, &pReadBuffer);
            if (framesToRead > 0) {
                std::memcpy(out, pReadBuffer, framesToRead * CHANNELS * sizeof(float));
                ma_pcm_rb_commit_read(&self->mRingBuffer, framesToRead);
            }
            if (framesToRead < frameCount) {
                std::memset(out + (framesToRead * CHANNELS), 0, (frameCount - framesToRead) * CHANNELS * sizeof(float));
            }
            (void)pInput;
        }
        // ------------ push pending
        void commitPendingSamples() {
            if (mLastRequestedAvailable == 0) return;

            ma_uint32 framesToWrite = mLastRequestedAvailable;
            void* pWriteBuffer;

            if (ma_pcm_rb_acquire_write(&mRingBuffer, &framesToWrite, &pWriteBuffer) == MA_SUCCESS && framesToWrite > 0) {
                std::memcpy(pWriteBuffer, mAudioBuffer.data(), framesToWrite * mChannels * sizeof(float));
                ma_pcm_rb_commit_write(&mRingBuffer, framesToWrite);
            }
            mLastRequestedAvailable = 0;
        }

        U32 getAvail() {
            //write does this commitPendingSamples();
            ma_uint32 availableFrames = ma_pcm_rb_available_write(&mRingBuffer);
            if (availableFrames > mBufferSize) {
                availableFrames = mBufferSize;
            }
            mLastRequestedAvailable = availableFrames;
            return availableFrames;
        }

    public:
        // ------------ Constructor // Destructor
        MiniAudioCallBackObject() : ValueObject(TypeMiniAudioCallBackObject),mClosed(true) { }

        ~MiniAudioCallBackObject() {
            Close();
        }

        // ------------ Close Device and RingBuffer
        void Close() {
            if  (!mClosed) {
                ma_device_uninit(&mDevice);
                ma_pcm_rb_uninit(&mRingBuffer);
                mClosed = true;
            }
        }

        // ------------ Open Device and Init RingBuffer
        bool Open(U32 sampleRate, U32 channels, U32 bufferSize) {
            if (!mClosed) {
                Tools::errorf("MiniAudio: Device is open i will not open it again!");
                return false;
            }

            mSampleRate = sampleRate; mChannels = channels; mBufferSize = bufferSize;
            mAudioBuffer.resize(mBufferSize * 2);
            ma_pcm_rb_init(ma_format_f32, mChannels, mBufferSize * 2, nullptr, nullptr, &mRingBuffer);

            ma_device_config config = ma_device_config_init(ma_device_type_playback);
            config.playback.format   = ma_format_f32;
            config.playback.channels = mChannels;
            config.sampleRate        = mSampleRate;
            config.dataCallback      = data_callback;
            config.pUserData         = this;

            ma_result result = ma_device_init(nullptr, &config, &mDevice);
            if (result != MA_SUCCESS) {
                Tools::errorf("MiniAudio: Failed to initialize device: %s (Code: %d)\n", ma_result_description(result), result);
                ma_pcm_rb_uninit(&mRingBuffer);
                return false;
            }

            result = ma_device_start(&mDevice);
            if (result != MA_SUCCESS) {
                Tools::errorf("MiniAudio: Failed to start device: %s (Code: %d)\n", ma_result_description(result), result);
                ma_pcm_rb_uninit(&mRingBuffer);
                return false;
            }
            mClosed = false;
            return true;
        }

        // ------- doSet
        bool doSet(uint32_t n, float f) {
            if (mClosed) return false;
            if (n >= mBufferSize) {
                Tools::errorf("MiniAudioObject->set buffer overflow!\n");
                return false;
            }
            mAudioBuffer[n] = f;
            return true;
        }
        // ------- doGet
        float doGet(uint32_t n) {
            if (mClosed) return false;
            if (n >= mBufferSize) {
                Tools::errorf("AudioObject->get buffer overflow!\n");
                return false;
            }
            return mAudioBuffer[n];
        }
        // ------- get sample rate
        U32 getSampleRate() {
            return mSampleRate;
        }
        // ------------ static Register Methods and Fields
         static void RegisterSymbols() {
            static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;

            RegisterAutoMethod(TypeMiniAudioCallBackObject, "close", &MiniAudioCallBackObject::Close);
            RegisterAutoMethod(TypeMiniAudioCallBackObject, "write", &MiniAudioCallBackObject::commitPendingSamples, {},"commit the pending bytes into audio stream.");
            RegisterAutoMethod(TypeMiniAudioCallBackObject, "set", &MiniAudioCallBackObject::doSet, {},"set a value at index");
            RegisterAutoMethod(TypeMiniAudioCallBackObject, "get", &MiniAudioCallBackObject::doGet, {},"get a value at index");

            RegisterAutoMethod(TypeMiniAudioCallBackObject, "getAvail", &MiniAudioCallBackObject::getAvail);
            RegisterAutoMethod(TypeMiniAudioCallBackObject, "getSampleRate", &MiniAudioCallBackObject::getSampleRate);

        }
        // -------------------------------------------------------------------------
    }; //  struct MiniAudioObject
    IMPLEMENT_CLASS(MiniAudioCallBackObject,TypeMiniAudioCallBackObject);
    // -------------------------------------------------------------------------
    //  Static Functions and Constants registry:
    // -------------------------------------------------------------------------
    void RegisterMiniAudioFunctions(Environment& env) {
        static bool registered = false; if (registered) return; registered = true;
        using namespace FunctionMap;
        // --------------------
        MiniAudioCallBackObject::RegisterSymbols();
        // --------------------
        RegisterFunction("MiniAudioCallback::new", [](std::span<Value> args, Value& ret) -> bool {
            MiniAudioCallBackObject* obj = new MiniAudioCallBackObject();
            U32 defSR = 8000; U32 defChannel = 1; //8k mono ;)
            U32 defBufferSize = 1024;
            if (args.size() > 0) defSR          = std::clamp(args[0].getUInt(), (U32)4000, (U32) 48000);
            if (args.size() > 1) defChannel     = std::clamp(args[1].getUInt(), (U32)1, (U32)16); //16?
            if (args.size() > 2) defBufferSize  = std::clamp(args[2].getUInt(), (U32)512, (U32) 65536);

            if (!obj->Open(defSR, defChannel, defBufferSize)) {
                return false;
            }
            ret = Value(obj);
            return true;
        }, "Initialize MiniAudioObject: MiniAudio::new [sampleRate:8000] [channel:1] [bufferSize:1024]");

    }
} //namespace DreiZehn
