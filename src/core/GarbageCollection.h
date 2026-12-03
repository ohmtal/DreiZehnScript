//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// GarbageCollection Singleton
//-----------------------------------------------------------------------------
#pragma once

#include <unordered_map>
#include <cassert>
#include <algorithm>
#include <vector>

#ifndef DREIZEHN_INITIAL_GARBAGE_SIZE
#define DREIZEHN_INITIAL_GARBAGE_SIZE 4096
#endif



namespace DreiZehn {

// -----------------------------------------------------------------------------
struct ValueObject;
// -----------------------------------------------------------------------------

class GarbageCollection {

    std::vector<ValueObject*> mGarbageCollection;
    int mLocked = 0;
    size_t mInsertCounter = 0;

    size_t garbage_chech_border = size_t( DREIZEHN_INITIAL_GARBAGE_SIZE / 2);

public:

    inline static void insert(ValueObject* obj) {
        return get().addToGarbageCollection(obj);
    }

    inline static void run(bool isShutDown = false) {
        return get().doGarbageCollection(isShutDown);
    }

    inline static void runForced() {
        return get().forceGCWhenBorder();
    }

    inline static size_t size() {
        return get().getGarbageSize();
    }
    inline static void print(int mode) {
        return get().listGarbageObjects(mode);
    }
    // NOTE: this is not assigned so be carefull can be deleted soon!
    inline static ValueObject* getValueObject(size_t index) {
        return get().getObjectValueByIndex(index);
    }

    inline static void lock() {
       get().mLocked++;
    }

    inline static void unlock() {
        get().mLocked--;
    }

    inline static const bool isLocked() {
        return get().mLocked > 0 ;
    }

    GarbageCollection() {
         mGarbageCollection.reserve(DREIZEHN_INITIAL_GARBAGE_SIZE);
    }
    ~GarbageCollection() {
        doGarbageCollection(true);
    }

protected:
    // ------------------------------------------------------------------------
    void doGarbageCollection(bool isShutDown);
    void forceGCWhenBorder();
    void addToGarbageCollection(ValueObject* obj);
    void removeFromGarbageCollection(ValueObject* obj);
    size_t getGarbageSize();
    void listGarbageObjects(int mode = 0);
    ValueObject* getObjectValueByIndex(size_t index);

private:

    static GarbageCollection& get() {
        static GarbageCollection instance;
        return instance;
    }

}; //GarbageCollection


struct GarbageCollectionLockGuard {
    GarbageCollectionLockGuard() { GarbageCollection::lock(); }
    ~GarbageCollectionLockGuard() { GarbageCollection::unlock(); }
};

} // namespace DreiZehn
