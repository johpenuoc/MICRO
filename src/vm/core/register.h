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

void set_reg(REG *reg, long int reserve_size);

#endif