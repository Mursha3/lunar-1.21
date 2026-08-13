#include "memory_manager.hpp"

uint8_t*   MemoryManager::heap_base   = nullptr;
size_t     MemoryManager::heap_offset = 0;
size_t     MemoryManager::heap_size   = 0;
FreeBlock* MemoryManager::free_list   = nullptr;
volatile long MemoryManager::spinlock = 0;

#ifdef _MSC_VER
extern "C" long _InterlockedCompareExchange(long volatile*, long, long);
#pragma intrinsic(_InterlockedCompareExchange)
#endif

void MemoryManager::lock() {
    for (;;) {
        #ifdef _MSC_VER
        if (_InterlockedCompareExchange(&spinlock, 1, 0) == 0) return;
        #else
        if (__sync_val_compare_and_swap(&spinlock, 0, 1) == 0) return;
        #endif
    }
}

void MemoryManager::unlock() {
    #ifdef _MSC_VER
    _InterlockedCompareExchange(&spinlock, 0, 1);
    #else
    __sync_val_compare_and_swap(&spinlock, 1, 0);
    #endif
}

bool MemoryManager::initialize() {
    heap_size = CHRONOS_HEAP_SIZE;
    heap_base = static_cast<uint8_t*>(
        ApiResolver::api.virtual_alloc(nullptr, heap_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)
    );
    if (!heap_base) return false;
    heap_offset = 0;
    free_list = nullptr;
    spinlock = 0;
    return true;
}

void* MemoryManager::alloc(size_t size) {
    size = CHRONOS_ALIGN(size, 16);
    if (size < sizeof(FreeBlock)) size = sizeof(FreeBlock);

    lock();

    FreeBlock* prev = nullptr;
    FreeBlock* best = nullptr;
    FreeBlock* best_prev = nullptr;
    FreeBlock* current = free_list;

    while (current) {
        if (current->size >= size) {
            if (!best || current->size < best->size) {
                best = current;
                best_prev = prev;
            }
        }
        prev = current;
        current = current->next;
    }

    if (best) {
        if (best->size >= size + sizeof(FreeBlock) + 16) {
            auto remaining = reinterpret_cast<FreeBlock*>(reinterpret_cast<uint8_t*>(best) + size);
            remaining->size = best->size - size;
            remaining->next = best->next;
            if (best_prev) best_prev->next = remaining;
            else free_list = remaining;
        } else {
            size = best->size;
            if (best_prev) best_prev->next = best->next;
            else free_list = best->next;
        }
        unlock();
        return best;
    }

    if (heap_offset + size > heap_size) {
        unlock();
        return nullptr;
    }

    void* ptr = heap_base + heap_offset;
    heap_offset += size;
    unlock();
    return ptr;
}

void* MemoryManager::alloc_executable(size_t size) {
    size = CHRONOS_ALIGN(size, 16);
    void* mem = ApiResolver::api.virtual_alloc(nullptr, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    return mem;
}

void MemoryManager::zero(void* ptr, size_t size) {
    secure_zero(ptr, size);
}

void MemoryManager::zero_and_free(void* ptr, size_t size) {
    if (!ptr || size == 0) return;
    size = CHRONOS_ALIGN(size, 16);
    if (size < sizeof(FreeBlock)) size = sizeof(FreeBlock);

    secure_zero(ptr, size);

    lock();
    auto block = static_cast<FreeBlock*>(ptr);
    block->size = size;
    block->next = free_list;
    free_list = block;
    unlock();
}

void MemoryManager::cleanup() {
    if (heap_base) {
        secure_zero(heap_base, heap_offset);
        ApiResolver::api.virtual_free(heap_base, 0, MEM_RELEASE);
        heap_base = nullptr;
    }
    heap_offset = 0;
    free_list = nullptr;
}
