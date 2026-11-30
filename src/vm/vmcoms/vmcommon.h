#ifndef VMCOMMON_H
#define VMCOMMON_H

#include "coms/common.h"
#include <stdint.h>

typedef uint64_t Item;

// thank you internet for teaching me
// about bitwise operations!
// more power to the keys c and v!
static inline Item create_item(enum _DATATYPE_ dtype, void *ptr)
{
    return ((uint64_t)dtype << 56ULL) | ((uintptr_t)ptr & 0x0000FFFFFFFFFFFFULL);
}

static inline enum _DATATYPE_ get_dtype(Item item) {
    return (enum _DATATYPE_)(item >> 56ULL);
}

static inline void* get_ptr(Item item) {
    return (void*)(uintptr_t)(item & 0x0000FFFFFFFFFFFFULL);
}

#endif