#include <filesystem>
#include <iostream>

#include "FileFunctions.h"
#include "core/engineApi.h"
namespace DreiZehn {
    // -------------------------------------------------------------------------
    bool FileStreamObject::file_seek(std::streamoff offset, std::ios_base::seekdir whence) {
        if (this->fileStream) {
            this->fileStream->seekg(offset, whence);
            this->fileStream->seekp(offset, whence);
            return !this->fileStream->fail();
        }
        else if (this->fileInput) {
            this->fileInput->seekg(offset, whence);
            return !this->fileInput->fail();
        }
        else if (this->fileOutput) {
            this->fileOutput->seekp(offset, whence);
            return !this->fileOutput->fail();
        }
        return false;
    }
    // -------------------------------------------------------------------------
    std::streampos FileStreamObject::file_tell() {
        if (this->fileStream) {
            std::streampos pos = this->fileStream->tellp();
            if (pos == std::streampos(-1)) {
                pos = this->fileStream->tellg();
            }
            return pos;
        }
        else if (this->fileInput) {
            return this->fileInput->tellg();
        }
        else if (this->fileOutput) {
            return this->fileOutput->tellp();
        }
        return std::streampos(-1);
    }
    // -------------------------------------------------------------------------
    bool FileStreamObject::doWrite(const char* str){
        if (!output) return false;
        *output << str;
        return true;
    }
    // -------------------------------------------------------------------------
    bool FileStreamObject::doWriteLn(const char* str){
        if (!output) return false;
        *output << str << "\r\n";
        return true;

    }
    // -------------------------------------------------------------------------
    Value FileStreamObject::doReadLn(U32 buffer_size){
        if (input && buffer_size > 0) {
            std::vector<char> buffer(buffer_size + 1, '\0');

            input->getline(buffer.data(), buffer.size());

            bool isEOF = input->eof();
            std::streamsize bytesRead = input->gcount();

            if (input->fail()) {
                input->clear(input->rdstate() & ~std::ios_base::failbit);
            }

            if (bytesRead > 0) {
                std::string line(buffer.data());

                if (!line.empty() && line.back() == '\r') {
                    line.pop_back();
                }

                return Value(line);
            } else {
                return  NumberNullValue;
            }
        } else {
            return  NumberNullValue;
        }
    }
    // -------------------------------------------------------------------------
    Value FileStreamObject::doRead(U32 bytes){
        if (input && bytes > 0) {
            std::string buffer(bytes, '\0');
            input->read(&buffer[0], bytes);
            std::streamsize bytesRead = input->gcount();

            if (bytesRead > 0) {
                if (static_cast<uint32_t>(bytesRead) < bytes) {
                    buffer.resize(bytesRead);
                    if (input->fail()) {
                        input->clear(input->rdstate() & ~std::ios_base::failbit);
                    }
                }
                return Value(buffer);
            } else {
                if (input->fail()) {
                    input->clear(input->rdstate() & ~std::ios_base::failbit);
                }
                return NumberNullValue;
            }
        } else {
            return NumberNullValue;
        }

    }
    // -------------------------------------------------------------------------
    bool FileStreamObject::doSeek(std::streamoff offset, U32 whenceRaw){
        std::ios_base::seekdir whence;

        switch (whenceRaw) {
            case 0: whence = std::ios_base::beg; break;
            case 1: whence = std::ios_base::cur; break;
            case 2: whence = std::ios_base::end; break;
            default:
                return false;
        }
        return (this->file_seek(offset, whence));
    }
    // -------------------------------------------------------------------------
    double FileStreamObject::doTell(){
        std::streampos pos = this->file_tell();

        if (pos == std::streampos(-1)) {
           return (-1.0);
        } else {
            return (static_cast<double>(pos));
        }
    }
    // -------------------------------------------------------------------------
    bool FileStreamObject::doFlush(){
        if (!output) return false;
        output->flush();
        return true;
    }
    // -------------------------------------------------------------------------
    void FileStreamObject::doClose(){
        if (this->fileInput)  this->fileInput.reset();
        if (this->fileOutput) this->fileOutput.reset();
        if (this->fileStream) this->fileStream.reset();

        this->input = nullptr;
        this->output = nullptr;
    }
    // -------------------------------------------------------------------------
    void FileStreamObject::RegisterSymbols() {
        static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;

        RegisterAutoMethod(TypeFileStreamObject,"write",&FileStreamObject::doWrite,{},"write to stream");
        RegisterAutoMethod(TypeFileStreamObject,"writeln",&FileStreamObject::doWriteLn,{},"write a line to stream");

        RegisterAutoMethod(TypeFileStreamObject,"read",&FileStreamObject::doRead,{},"read from stream");
        RegisterAutoMethod(TypeFileStreamObject,"readln",&FileStreamObject::doReadLn,{},"read a line from stream");

        RegisterAutoMethod(TypeFileStreamObject,"seek",&FileStreamObject::doSeek,{},"seek in stream");
        RegisterAutoMethod(TypeFileStreamObject,"tell",&FileStreamObject::doTell,{},"tell the current position or -1 if failed");

        RegisterAutoMethod(TypeFileStreamObject,"flush",&FileStreamObject::doFlush,{},"flush the stream");
        RegisterAutoMethod(TypeFileStreamObject,"close",&FileStreamObject::doClose,{},"close the stream");
    }
    // -------------------------------------------------------------------------
    // -------------------------------------------------------------------------
    void RegisterFileFunctions(Environment& env) {
        static bool registered = false; if (registered) return; registered = true;

        // ---------------------------------------------------------------------
        RegisterAutoFunction("file::exists", [](const std::string& path) -> bool {
            std::error_code ec;
            return std::filesystem::exists(path, ec);
        }, {}, "return true if the file or directory exists");
        // ---------------------------------------------------------------------
        RegisterAutoFunction("file::readText", [](const std::string& path) -> std::string {
            std::ifstream file(path, std::ios::in | std::ios::binary);
            if (!file.is_open()) return "";
            std::ostringstream ss;
            ss << file.rdbuf();
            return ss.str();
        }, {}, "read entire file content as string");
        // ---------------------------------------------------------------------
        RegisterAutoFunction("file::writeText", [](const std::string& path, const std::string& content) -> bool {
            std::ofstream file(path, std::ios::out | std::ios::binary | std::ios::trunc);
            if (!file.is_open()) return false;
            file << content;
            return file.good();
        }, {}, "write string content to file (overwrites existing file)");
        // ---------------------------------------------------------------------
        RegisterAutoFunction("file::appendText", [](const std::string& path, const std::string& content) -> bool {
            std::ofstream file(path, std::ios::out | std::ios::binary | std::ios::app);
            if (!file.is_open()) return false;
            file << content;
            return file.good();
        }, {}, "append string content to file");
        // ---------------------------------------------------------------------
        RegisterAutoFunction("file::listFiles", [](const std::string& dirPath) -> std::vector<std::string> {
            std::vector<std::string> result;
            std::error_code ec;
            for (const auto& entry : std::filesystem::directory_iterator(dirPath, ec)) {
                if (entry.is_regular_file(ec)) {
                    result.push_back(entry.path().filename().string());
                }
            }
            return result;
        }, {}, "return list of filenames in directory");
        // ---------------------------------------------------------------------
        RegisterAutoFunction("file::createDir", [](const std::string& dirPath) -> bool {
            std::error_code ec;
            return std::filesystem::create_directories(dirPath, ec);
        }, {}, "create directory and any missing parent directories");
        // ---------------------------------------------------------------------

        // ---------------------------------------------------------------------
        // ---------------------------------------------------------------------
        using namespace FunctionMap;

        RegisterConstants("fs::seek_beg", NumberNullValue);
        RegisterConstants("fs::seek_cur", Value(1));
        RegisterConstants("fs::seek_end", Value(2));


        FileStreamObject::RegisterSymbols();

        // Constructor
        RegisterFunction("FileStream::open", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 2 || !args[0].isString() || !args[1].isString()) {
                Tools::errorf("Usage: FileStream::open filename mode");
                ret = NumberNullValue;
                return true;
            }

            std::string filename = args[0].getStringRef();
            std::string mode = args[1].getStringRef();

            FileStreamObject* fs = new FileStreamObject();

            if (filename == "fs://stdin" ) {
                fs->input = &std::cin;
            }
            else if (filename == "fs://stdout" ) {
                fs->output = &std::cout;
            }
            else {

                std::ios_base::openmode openMode = std::ios::binary;
                bool useStream = true;

                if (mode == "r") {
                    fs->fileInput = std::make_unique<std::ifstream>(filename, openMode);
                    if (!fs->fileInput->is_open()) {
                        /*bad idea! break the garbage collection!: delete fs;*/
                        ret = NumberNullValue; return true;
                    }
                    fs->input = fs->fileInput.get();
                    useStream = false; // Wir nutzen hier noch den alten ifstream
                }
                else if (mode == "r+") {
                    openMode |= std::ios::in | std::ios::out;
                }
                else if (mode == "w") {
                    openMode |= std::ios::out | std::ios::trunc;
                }
                else if (mode == "w+") {
                    openMode |= std::ios::in | std::ios::out | std::ios::trunc;
                }
                else if (mode == "a") {
                    openMode |= std::ios::out | std::ios::app;
                }
                else if (mode == "a+") {
                    openMode |= std::ios::in | std::ios::out | std::ios::app;
                }

                if (useStream && mode != "r") {
                    fs->fileStream = std::make_unique<std::fstream>(filename, openMode);
                    if (!fs->fileStream->is_open()) {
                        delete fs;
                        ret = NumberNullValue;
                        return true;
                    }
                    fs->input = fs->fileStream.get();
                    fs->output = fs->fileStream.get();
                }

            }

            ret = Value(fs);
            return true;
        },"return a Filestream object: FileStream::open filename mode:[r,w,a,r+,w+,a+]. filename can be also `fs://stdin` or `fs://stdout`");



    };

}
