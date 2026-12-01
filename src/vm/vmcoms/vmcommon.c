#include <stdio.h>
#include <stdint.h>

#include "src/vm/vmcoms/vmcommon.h"
#include "coms/common.h"

//#include "src/vm/core/arena.h"


#define HASHMAP_INIT_SIZE_SCALE 32
#define ID_SIZE sizeof(ID)
#define HASHMAP_INIT_SIZE (HASHMAP_INIT_SIZE_SCALE * ID_SIZE)
#define HASHMAP_SIZE_INCREASE 2


void create_hashmap(Hashmap *hm)
{
    hm->table = (ID *)alloc(HASHMAP_INIT_SIZE);
    hm->size = HASMPA_INIT_SIZE_SCALE;
}

uint64_t fnv1a_hash(const char *s, size_t len)
{
    uint64_t hash = 0x811c9dc5;
    for (size_t i = 0; i < len; ++i)
        {
            hash ^= (uint64_t)s[i];
            hash *= 0x01000193;
        }
        
    return hash;
}