#ifndef DRIVER_H
#define DRIVER_H

#include "coms/common.h"
#include "src/vm/vmcoms/vmcommon.h"

#include "src/vm/core/arena.h"
#include "src/vm/core/register.h"

void variable_conversion(ByteStream *bs, ByteStreamIndex *bsi);

void cmd_proc(Hashmap *global, Hashmap *local, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int id);
void con_proc(Hashmap *global, Hashmap *local, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int id);

void loop_through(Hashmap *global, Hashmap *local, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi,  int id);

void pipeline(void *bytestream_bytestreamindex);

#endif