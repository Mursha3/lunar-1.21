#pragma once
#include "api_resolver.hpp"

struct FreeBlock {
    FreeBlock* next;
    size_t     size;
};

class MemoryManager {
public:
    static bool  initialize();
    static void* alloc(size_t size);
    static void* alloc_executable(size_t size);
    static void  zero(void* ptr, size_t size);
    static void  zero_and_free(void* ptr, size_t size);
    static void  cleanup();

private:
    static uint8_t*   heap_base;
    static size_t     heap_offset;
    static size_t     heap_size;
    static FreeBlock* free_list;
    static volatile long spinlock;

    static void lock();
    static void unlock();
};
