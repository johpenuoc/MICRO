#ifndef REGISTER_H
#define REGISTER_H

#include <stdint.h>

#include "src/vm/core/arena.h"
#include "src/vm/vmcoms/vmcommon.h"

extern Bucket M_REG_BUCKET;
extern Bucket S_REG_BUCKET;

typedef union
{
    
    struct 
    {
        enum _DATATYPE_ datatype;
        void *val;   
        short int index;
        int len;
    } norm;
    
    enum _COMMAND_ cmdt;
    
} VAR;

typedef struct
{
    VAR **arr;
    int ptr;
    size_t size;
    
} REG;

static inline void set_reg(Bucket *MEM_SPACE, REG *reg, long int reserve_size)
{
    reg_space_init(MEM_SPACE, reserve_size);
    reg->ptr = 0;
    reg->size = reserve_size;
    
    reg->arr = reg_alloc(MEM_SPACE, sizeof(void *) * reserve_size);
}

#endif
