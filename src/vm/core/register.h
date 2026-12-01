#ifndef REGISTER_H
#define REGISTER_H

#include <stdint.h>

#include "src/vm/core/arena.h"
#include "src/vm/vmcoms/vmcommon.h"


typedef struct
{
    Bucket stack;
    int pointer;
    
} REG;

static inline void set_reg(REG *reg, long int reserve_size)
{
    reg_space_init(&reg->stack, reserve_size);
    reg->pointer = 0;
}

#endif