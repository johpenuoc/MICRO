#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include "vm/core/register.h"

#include "src/vm/core/arena.h"
#include "src/vm/vmcoms/vmcommon.h"


void set_reg(REG *reg, long int reserve_size)
{
    reg_space_init(&reg->stack, reserve_size);
    reg->pointer = 0;
}