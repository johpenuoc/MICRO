#ifndef DRIVER_H
#define DRIVER_H

#include "coms/common.h"

void cmd_proc(Hashmap *HM, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int id);
void con_proc(Hashmap *HM, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int id);

void pipeline(void *bytestream_bytestreamindex);

#endif