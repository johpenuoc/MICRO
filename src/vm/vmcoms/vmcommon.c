#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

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
    for (int i = 0; i < HASHMAP_INIT_SIZE_SCALE; ++i)
        {
            ID *item = alloc(ID_SIZE);
            item->key = NULL;
            hm->table[i] = *item;
        }
    hm->size = HASHMAP_INIT_SIZE;
    hm->len = HASHMAP_INIT_SIZE_SCALE;
    hm->isize = HASHMAP_INIT_SIZE_SCALE;
    
    printf("\nHASHMAP RESERVING \t: \t%.2fKiB\n", ((float)HASHMAP_INIT_SIZE / 1024.0f));
}

/*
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
*/

uint64_t fnv1a_hash(const char *s, size_t len)
{
    uint64_t hash = 0xcbf29ce484222325ULL;;
    for (size_t i = 0; i < len; ++i)
        {
            hash ^= (uint64_t)s[i];
            hash *= 0x100000001b3ULL;
        }
        
    return hash;
}

void store(Hashmap *hm, char *key, size_t len, void *value, enum _DATATYPE_ dtype, int id)
{
    const char *s = key;
    uint64_t fnv1a_hashed = fnv1a_hash(s, len);
    uint64_t hash_value = hash(&fnv1a_hashed, (size_t)hm->isize);
    ID *item = &hm->table[hash_value];
    
    // this needs fixing
    /*if (hm->len > HASHMAP_INIT_SIZE_SCALE)
        {
            hm->size *= HASHMAP_SIZE_INCREASE;
            hm->table = ralloc(hm->table, hm->size);
        }*/
    
    if (item->key == NULL)
        {
            printf("saving: %s at pos %lu\n", key, hash_value); 
            item->key = alloc(len + 1);
            memcpy(item->key, key, len + 1);
            item->value = value;
            item->dtype = dtype;
            item->index = id;
            item->next = NULL;
            hm->len++;
            return;
        }
    
    while (1)
        {
            if (strcmp(item->key, key) == 0)
                {
                    item->value = value;
                    item->dtype = dtype;
                    item->index = id;
                    return;
                }
            if (item->next == NULL) break;
            item = item->next;
        }
        
    item->next = alloc(ID_SIZE);
    item = item->next;
    
    item->key = alloc(len + 1);
    memcpy(item->key, key, len + 1);
    item->value = value;
    item->dtype = dtype;
    item->index = id;
    item->next = NULL;
    hm->len++;
}

ID *fetch(Hashmap *hm, char *key, size_t len)
{
    printf("inside fetch, key: %s\n", key);
    const char *s = key;
    uint64_t fnv1a_hashed = fnv1a_hash(s, len);
    uint64_t hash_value = hash(&fnv1a_hashed, (size_t)hm->isize);
    ID *item = &hm->table[hash_value];
    
    while (item != NULL && item->key != NULL)
        {
            debugp("do we loop at all?");
            if (strcmp(item->key, key) == 0) return item;
            
            item = item->next;
        }
    printf("returning NULL with %s at pos %lu\n", key, hash_value);
    return NULL;
}

void delete(Hashmap *hm, char *key, size_t len)
{
    const char *s = key;
    uint64_t fnv1a_hashed = fnv1a_hash(s, len);
    uint64_t hash_value = hash(&fnv1a_hashed, (size_t)hm->isize);
    ID *item = &hm->table[hash_value];
    
    ID *prev = NULL;
    while (item != NULL && item->key != NULL && strcmp(item->key, key) != 0)
        {
            prev = item;
            item = item->next;
        }
    
    item->key = NULL;
    item->value = NULL;
    item->dtype = 0;
    item->index = 0;
    
    if (prev == NULL)
        {
            ID *next_item = item->next;
            if (next_item != NULL)
                {
                    item->key = next_item->key;
                    item->value = next_item->value;
                    item->dtype = next_item->dtype;
                    if (next_item->next != NULL) item->next = next_item->next;
                    else item->next = NULL;
                    return;
                }
        }
    else prev->next = item->next;
}