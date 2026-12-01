#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <string.h>

#include "src/vm/core/arena.h"

#include "coms/common.h"


//                       10Kb
//#define HEAP_RESERVE 1024 * 10
// creates the potential to have 10Kb * 2^5
#define HEAP_BUCKETS 5
// everytime the program needs more space,
// it doubles the current space (rate of 2)
#define HEAP_GROWTH 2



void reg_space_init(Bucket *bucket, long int HEAP_SIZE)
{   
    Heap heap;
    heap.size = HEAP_SIZE;
    heap.heap = calloc(1, heap.size);
    heap.offset = 0;
    heap.roffset = 0;
    
    bucket->boffset = 0;
    bucket->buckets = calloc(HEAP_BUCKETS, sizeof(Heap));
    bucket->buckets[bucket->boffset] = heap;
}

void *reg_alloc(Bucket *bucket, size_t size)
{   
    // check if its been initalised
    if (bucket->buckets == NULL) return NULL;

    Heap *heap = &bucket->buckets[bucket->boffset];
    
    // check if its been initalised
    if (heap->heap == NULL) return NULL;

    // we check 'pad' the alloc_size
    //            the extra one is a 'header' that stores the size of the data
    size_t alloc_size = (size + 7) - ((size + 7) % 8) + 8;

    void *ptr;
    // check if there's enough room
    if (heap->offset + alloc_size > heap->size)
        {
            // we create a new bucket
            /*Heap new_heap;
            new_heap.size = heap_incr;
            new_heap.heap = malloc(new_heap.size);
            new_heap.offset = alloc_size;
            new_heap.roffset = alloc_size;*/
            bucket->boffset++;
            // we quickly check if there are too many buckets.
            // if so, we start overwriting the first bucket
            //             -- wrap around --
            if (bucket->boffset + 1 > HEAP_BUCKETS) bucket->boffset = 0;
            
            Heap *next_heap = &bucket->buckets[bucket->boffset];
            if (next_heap->heap == NULL) //if (next_heap->heap != NULL) hfree(&bucket->buckets[bucket->boffset]);    
                {
                    next_heap->size = heap->size * HEAP_GROWTH;
                    next_heap->heap = malloc(next_heap->size);
                    next_heap->offset = 0;
                    next_heap->roffset = 0;
                    
                    bucket->buckets[bucket->boffset] = *next_heap;
                }
            else
                {
                    next_heap->offset = 0;
                    next_heap->roffset = 0;
                }
            
            heap = next_heap;
        }
        
    
    ptr = (void *)&((uint8_t *)heap->heap)[heap->offset];
    
    // we store the size of the data
    *(size_t *)ptr = size;
    ptr = (uint8_t *)ptr + sizeof(size_t);
    
    heap->offset += alloc_size;
    heap->roffset = alloc_size;
    
    return (void *)ptr;
}

void *reg_realloc(Bucket *bucket, void *ptr, size_t size)
{
    if (ptr == NULL) return alloc(size);
    
    ptr = (uint8_t *)ptr - sizeof(size_t);
    
    Heap *heap = &bucket->buckets[bucket->boffset];
    size_t prev_size = *(size_t *)ptr;
    size_t copy_size = (prev_size < size) ? prev_size : size;
    
    // the pointer is at the end of the memory, so
    // we simply just increase its space
    if ((void *)ptr == (void *)&((uint8_t *)heap->heap)[heap->offset - heap->roffset])
        {
            int tmp = bucket->boffset;
            heap->offset -= heap->roffset;
            void *new_ptr = alloc(size);
            
            if (tmp != bucket->boffset) 
                {
                    heap->offset += heap->roffset;
                    
                    //size_t alloc_size = (size + 7) - ((size + 7) % 8);
                    memcpy(new_ptr, (uint8_t *)ptr + sizeof(size_t), copy_size);
                    // idk
                }
            
            // the memory is already copied over because
            // we're using the same space
            return new_ptr;
        }
    
    void *new_ptr = reg_alloc(bucket, size);
    
    //size_t alloc_size = (size + 7) - ((size + 7) % 8);
    // we get the header which contains the previous size
    memcpy(new_ptr, (uint8_t *)ptr + sizeof(size_t), copy_size);
    
    return new_ptr;
}

void *fetch(Bucket *bucket, int id)
{
    Heap *heap = &bucket->buckets[bucket->boffset];
    return (void *)(((uint8_t *)heap->heap) + (heap->offset - heap->roffset - id));
    //return (void *)(&((uint8_t *)heap->heap)[heap->offset - heap->roffset - id]);
}

static void _hfree(Heap *heap)
{
    free(heap->heap);
    
    heap->heap = NULL;
    heap->offset = 0;
    heap->size = 0;
    
    heap->roffset = 0;
}

static void _bfree(Bucket *bucket)
{
    free(bucket->buckets);
    bucket->buckets = NULL;
    bucket->boffset = 0;
}

void free_reg(Bucket *bucket)
{
    for (int i = 0; i < HEAP_BUCKETS; ++i)
        {
            if (bucket->buckets[i].heap != NULL) _hfree(&bucket->buckets[i]);
        }
    _bfree(bucket);
    bucket->boffset = 0;
}