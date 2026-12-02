#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "src/vm/driver.h"

#include "coms/common.h"
#include "src/vm/vmcoms/vmcommon.h"

#include "src/vm/core/arena.h"
#include "src/vm/core/register.h"

#define M_REG_RES (1024l * 10l) 
#define S_REG_RES 1024l


void variable_conversion(ByteStream *bs, ByteStreamIndex *bsi)
{
    // basically, the idea is that we allocate
    // a pointer-to-pointer array and give each
    // variable an index to the pointer-to-pointer
    // array, which will contain a pointer to the
    // value of that variable.
    // its faster than using a hashmap for everything
    
    Bucket varlist_reserve;
    reg_space_init(&varlist_reserve, 32);
    
    // must be empty to begin with
    void **varlist = alloc(sizeof(uintptr_t) * 16);
    int vl_size = 16;
    
    Hashmap *hm = alloc(sizeof(Hashmap));
    create_hashmap(&hm);
    
    int _id = 0;
    
    // do the main bytestream first
    for (int i = 0; i < bs->streamln; ++i)
        {
            Instruction *ins = &(bs->stream[i]);
            
            if (isn->isnt != __CMD) continue;
            
            Instruction *cmd = &(isn->data.cmd);
            switch (cmd->cmdt)
                {
                    case _STO:
                        {
                            if (cmd->flag == __CONSUME__) continue;
                            if (fetch(&hm, cmd->val) != NULL) continue;
                        
                            int *id = alloc(sizeof(int));
                            *id = _id;
                            store(&hm, cmd->val, strlen(cmd->val), (void *)id, _INT_);
                            
                            bs->stream[i].index = *id;
                            if (_id >= vl_size) 
                                {
                                    vl_size += 16;
                                    varlist = ralloc(*varlist, vl_size);  
                                }
                            
                            _id++;
                        }
                        break;
                    case _LOAD:
                        {
                            int *id = alloc(sizeof(int));
                            *id = _id;
                            _id++;
                            store(&hm, cmd->val, strlen(cmd->val), (void *)id, _INT_);
                        }
                        break;
                    
                    default:
                        continue;
                }                
        }
}

//static inline __attribute__((always_inline)) void cmd_proc(Hashmap *HM, REG *m_reg, REG *s_reg, CMD *cmd)
void cmd_proc(Hashmap *global, Hashmap *local, REG *m_reg, REG *s_reg, ByteStreamIndex *bs, int id)
{   
    CMD *cmd = bs->stream[i].data.cmd;
    
    enum _COMMAND_ cmdt = cmd->cmdt;
    char *id = cmd->val;
    enum _FLAG_ flag = cmd->flag;
    switch (cmdt) 
        {
            case _ADD:
                break;
            case _SUB:
                break;
            case _MUL:
                break;
            case _DIV:
                break;
            
            case _PUSH:
                break;
            case _CALL:
                break;
            
            case _STO:
                break;
            case _STO_SEQ:
                break;
            case _PROVIDE:
                break;
            case _STO_SEQUEL:
                break;
            
            case _LOAD:
                break;
            case _LOAD_SEQ:
                break;
            
            case _SCOPE_START:
                loop_through(global, m_reg, s_reg, bs, i + 1)
                break;
            case _SCOPE_END:
                break;
            
            case _INVERSE:
                break;
            case _GT:
                break;
            case _LT:
                break;
            case _GTET:
                break;
            case _LTET:
                break;
            case _EQUIV:
                break;
            
            case _JUMP_IF_TRUE:
                break;
            case _JUMP_IF_FALSE:
                break;
            case _JUMP:
                break;
            
            case _CLASS_INIT:
                break;
            case _IMPORT:
                break;
        }
}

//static inline __attribute__((always_inline)) 
void con_proc(Hashmap *global, Hashmap *local, REG *m_reg, REG *s_reg, ByteStreamIndex *bs, int id)
{
    CMD *con = stream[i].data.con;
    
    char *value = con->val;
    switch (con->datat) 
        {
            case _INT_:
                break;
            case _STRING_:
                break;
            case _FLOAT_:
                break;
        }
}

void loop_through(Hashmap *global, Hashmap *local, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi,  int id)
{
    // at each one, we create a new hashmap.
    // that's because each 'loop_through' is 
    // basically (execute SCOPE_START)
    Hashmap local;
    create_hashmap(&local);
    
    for (int i = id; i < bs->streamln; ++i)
        {   
            Instruction ins = stream[i];
            
            switch (ins.isnt)
                {
                    case __CMD:
                        cmd_proc(global, &local, &m_reg, &s_reg, bs, bsi, i);
                        break;
                    case __CON:
                        con_proc(global, &local, &m_reg, &s_reg, bs, bsi, i);
                        break;
                    case __MEM:
                        printf("\n-->Hit MEM<--\n");
                        exit(EXIT_FAILURE);
                        break;
                        
                    default:
                        __builtin_unreachable();
                }
        }
}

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
    
    // we set up the global variables hashmap
    Hashmap global;
    create_hashmap(&global);
    
    Hashmap local;
    create_hashmap(&local);
    
    
    // main loop here
    loop_through(&global, &local, &m_reg, &s_reg, bs, bsi, 0);
}