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


// HASHMAP STUFF

typedef struct ID_TAG
{
    char *key;
    void *value;
    enum _DATATYPE_ dtype;
    struct ID_TAG *next;
    
    int index;
    
} ID;

typedef struct
{
     ID *table;
     size_t size;
     int isize;
     int len;
        
} Hashmap;

void create_hashmap(Hashmap *hm);

uint64_t fnv1a_hash(const char *s, size_t len);

static inline size_t hash(uint64_t *hash_value, size_t capacity)
{
    size_t index = *hash_value & (capacity - 1);
}

void store(Hashmap *hm, char *key, size_t len, void *value, enum _DATATYPE_ dtype, int id);
ID *fetch(Hashmap *hm, char *key, size_t len);
void delete(Hashmap *hm, char *key, size_t len);

// =============


#endif