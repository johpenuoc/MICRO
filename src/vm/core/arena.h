#ifndef ARENA_H
#define ARENA_H

#include <stdio.h>
#include <stdint.h>

#include "coms/common.h"

void reg_space_init(Bucket *bucket, long int HEAP_SIZE);
void *reg_alloc(Bucket *bucket, size_t size);
void *reg_realloc(Bucket *bucket, void *ptr, size_t size);
void *fetch(Bucket *bucket, int id);
static void _hfree(Heap *heap);
static void _bfree(Bucket *bucket);
void free_reg(Bucket *bucket);

#endif