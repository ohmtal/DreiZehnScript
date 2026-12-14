//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// FileStream
//-----------------------------------------------------------------------------
#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <memory>

#include "core/FunctionMap.h"
#include "Globals.h"
#include "core/engineApi.h"

namespace DreiZehn {

inline const int TypeFileStreamObject = RegisterUserObjectType("FileStream");


struct FileStreamObject : public ValueObject {
    std::istream* input = nullptr;
    std::ostream* output = nullptr;

    std::unique_ptr<std::ifstream> fileInput = nullptr;
    std::unique_ptr<std::ofstream> fileOutput = nullptr;
    std::unique_ptr<std::fstream> fileStream = nullptr;

    FileStreamObject() : ValueObject(TypeFileStreamObject) { }
    ~FileStreamObject() { }

    inline static ValueObjectProperty writeProp, writelnProp, readProp, readlnProp
        , seekProp, tellProp, flushProp, closeProp;

    // -------------------------------------------------------------------------
    bool file_seek(std::streamoff offset, std::ios_base::seekdir whence);
    std::streampos file_tell();

    bool doWrite(const char* str);
    bool doWriteLn(const char* str);
    std::string doRead(U32 buffer_size);
    std::string doReadLn(U32 bytes);
    bool doSeek(std::streamoff offset,U32 whenceRaw);
    double doTell();
    bool doFlush();
    void doClose();

    static void RegisterSymbols();
    // -------------------------------------------------------------------------

    // // // inline bool onMethodCall(Environment& env, uint32_t methodId, ValueSpan args, Value& ret) override {
    // // //     // ------- write
    // // //     if (writeProp.matchMethod(methodId, args) == 1) {
    // // //         if (output && args[0].isString()) {
    // // //             *output << args[0].getStringRef();
    // // //             ret = Value(1);
    // // //         } else {
    // // //             ret = NumberNullValue;
    // // //         }
    // // //         return true;
    // // //     }
    // // //     // ------- writeln
    // // //     if (writelnProp.matchMethod(methodId, args) == 1) {
    // // //         if (output && args[0].isString()) {
    // // //             *output << args[0].getStringRef() << "\r\n";
    // // //             ret = Value(1);
    // // //         } else {
    // // //             ret = NumberNullValue;
    // // //         }
    // // //         return true;
    // // //     }
    // // //
    // // //
    // // //     // ------- readln (like  PHP's fgets mit Buffersize)
    // // //     else if (readlnProp.matchMethod(methodId, args) == 1) {
    // // //         uint32_t buffer_size = args[0].getUInt();
    // // //
    // // //         if (input && buffer_size > 0) {
    // // //             std::vector<char> buffer(buffer_size + 1, '\0');
    // // //
    // // //             input->getline(buffer.data(), buffer.size());
    // // //
    // // //             bool isEOF = input->eof();
    // // //             std::streamsize bytesRead = input->gcount();
    // // //
    // // //             if (input->fail()) {
    // // //                 input->clear(input->rdstate() & ~std::ios_base::failbit);
    // // //             }
    // // //
    // // //             if (bytesRead > 0) {
    // // //                 std::string line(buffer.data());
    // // //
    // // //                 if (!line.empty() && line.back() == '\r') {
    // // //                     line.pop_back();
    // // //                 }
    // // //
    // // //                 ret = Value(line);
    // // //             } else {
    // // //                 ret = NumberNullValue;
    // // //             }
    // // //         } else {
    // // //             ret = NumberNullValue;
    // // //         }
    // // //         return true;
    // // //     }
    // // //
    // // //     // ------- read
    // // //     else if (readProp.matchMethod(methodId, args) == 1) {
    // // //         uint32_t bytes = args[0].getUInt();
    // // //         if (input && bytes > 0) {
    // // //             std::string buffer(bytes, '\0');
    // // //             input->read(&buffer[0], bytes);
    // // //             std::streamsize bytesRead = input->gcount();
    // // //
    // // //             if (bytesRead > 0) {
    // // //                 if (static_cast<uint32_t>(bytesRead) < bytes) {
    // // //                     buffer.resize(bytesRead);
    // // //                     if (input->fail()) {
    // // //                         input->clear(input->rdstate() & ~std::ios_base::failbit);
    // // //                     }
    // // //                 }
    // // //                 ret = Value(buffer);
    // // //             } else {
    // // //                 if (input->fail()) {
    // // //                     input->clear(input->rdstate() & ~std::ios_base::failbit);
    // // //                 }
    // // //                 ret = NumberNullValue;
    // // //             }
    // // //         } else {
    // // //             ret = NumberNullValue;
    // // //         }
    // // //         return true;
    // // //     }
    // // //
    // // //     // ------- seek
    // // //     else if (seekProp.matchMethod(methodId, args) == 1) {
    // // //         // bool file_seek(std::streamoff offset, std::ios_base::seekdir whence)
    // // //
    // // //         std::streamoff offset = static_cast<std::streamoff>(args[0].getDouble());
    // // //         unsigned int whenceRaw = args[1].getUInt();
    // // //         std::ios_base::seekdir whence;
    // // //
    // // //         switch (whenceRaw) {
    // // //             case 0: whence = std::ios_base::beg; break;
    // // //             case 1: whence = std::ios_base::cur; break;
    // // //             case 2: whence = std::ios_base::end; break;
    // // //             default:
    // // //                 ret = Value(false); // Ungültiger Modus übergeben
    // // //                 return true;
    // // //         }
    // // //
    // // //         ret = Value(this->file_seek(offset, whence));
    // // //         return true;
    // // //     }
    // // //     // ------- tell
    // // //     else if (tellProp.matchMethod(methodId, args) == 1) {
    // // //         std::streampos pos = this->file_tell();
    // // //
    // // //         if (pos == std::streampos(-1)) {
    // // //             ret = Value(-1.0);
    // // //         } else {
    // // //             ret = Value(static_cast<double>(pos));
    // // //         }
    // // //         return true;
    // // //     }
    // // //     // ------- flush
    // // //     else if (flushProp.matchMethod(methodId, args) == 1) {
    // // //         if (output) {
    // // //             output->flush();
    // // //             ret = Value(1);
    // // //         } else {
    // // //             ret = NumberNullValue;
    // // //         }
    // // //         return true;
    // // //     }
    // // //     else if (closeProp.matchMethod(methodId, args) == 1) {
    // // //         if (this->fileInput)  this->fileInput.reset();
    // // //         if (this->fileOutput) this->fileOutput.reset();
    // // //         if (this->fileStream) this->fileStream.reset();
    // // //
    // // //         this->input = nullptr;
    // // //         this->output = nullptr;
    // // //
    // // //         ret = Value(1);
    // // //         return true;
    // // //     }
    // // //
    // // //     ret = NumberNullValue;
    // // //     return true;
    // // //
    // // // }
};
IMPLEMENT_CLASS(FileStreamObject,TypeFileStreamObject)

void RegisterFileFunctions(Environment& env);

} //namespace
