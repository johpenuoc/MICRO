#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/vm/driver.h"

#include "coms/common.h"
#include "src/vm/vmcoms/vmcommon.h"

#include "src/vm/core/arena.h"
#include "src/vm/core/register.h"

#define M_REG_RES (1024l * 10l) 
#define S_REG_RES 1024l

void pipeline(void *bytestream_bytestreamindex)
{
    // load in the main bytestream and 
    // the bytestream of functions/classes
    ByteStream *bs = &((ByteStream *)bytestream_bytestreamindex)[0];
    ByteStreamIndex *bsi = &((ByteStreamIndex *)bytestream_bytestreamindex)[1];
    
    // initialize each of the registers
    REG m_reg;
    set_reg(&m_reg, M_REG_RES);
    
    // the side register or buffer
    REG s_reg;
    set_reg(&s_reg, S_REG_RES);
    
    
    // main loop here
    for (int i = 0; i < bs->streamln; ++i)
        {
            // we will process the commands
            // in here!
        }
}