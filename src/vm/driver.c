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

void loop_through(Hashmap *global, Hashmap *local, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi,  int id);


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
    Hashmap hm;
    create_hashmap(&hm);
    int _id = 0;
    
    // do the main bytestream first
    for (int i = 0; i < bs->streamln; ++i)
        {
            Instruction *ins = &(bs->stream[i]);
            
            if (ins->isnt == __CMD)
                {
                     CMD *cmd = &(ins->data.cmd);
                     printf("::: %s\n", cmdt_types[cmd->cmdt]);
                     switch (cmd->cmdt)
                        {
                            case _STO:
                                {
                                    if (cmd->val == NULL) continue;
                                    if (cmd->flag == __CONSUME__) continue;
                                    if (fetch(&hm, cmd->val, strlen(cmd->val)) != NULL) continue;
                                
                                    int *id = alloc(sizeof(int));
                                    *id = _id;
                                    store(&hm, cmd->val, strlen(cmd->val), (void *)id, _INT_, _id);
                                    
                                    const char *s = cmd->val;
                                    uint64_t fnv1a_hashed = fnv1a_hash(s, strlen(cmd->val));
                                    uint64_t hash_value = hash(&fnv1a_hashed, (size_t)hm.isize);
                                    ID *item = &hm.table[hash_value];
                                    
                                    printf("ITEM STUFF: %s at %d\n", item->key, item->index);
                                    
                                    bs->stream[i].data.cmd.index = *id;
                                    if (_id >= vl_size) 
                                        {
                                            vl_size += 16;
                                            varlist = ralloc(varlist, vl_size);  
                                        }
                                    
                                    _id++;
                                }
                                break;
                            case _LOAD:
                                {
                                    if (cmd->val == NULL) continue;
                                    if (cmd->flag == __CONSUME__) continue;
                                    ID *fetched = fetch(&hm, cmd->val, strlen(cmd->val));
                                    if (fetched != NULL) 
                                        {                                        
                                            printf("ITEM %s ALREADY STORED AT %lu\n", fetched->key, fetched->index);
                                            
                                            int *id = alloc(sizeof(int));
                                            *id = fetched->index;
                                            bs->stream[i].data.cmd.index = *id;
                                            
                                            continue;
                                        }
                                    int *id = alloc(sizeof(int));
                                    *id = _id;
                                    store(&hm, cmd->val, strlen(cmd->val), (void *)id, _INT_, _id);
                                    
                                    const char *s = cmd->val;
                                    uint64_t fnv1a_hashed = fnv1a_hash(s, strlen(cmd->val));
                                    uint64_t hash_value = hash(&fnv1a_hashed, (size_t)hm.isize);
                                    ID *item = &hm.table[hash_value];
                                    
                                    printf("ITEM STUFF: %s at %d\n", item->key, item->index);
                                    
                                    bs->stream[i].data.cmd.index = *id;
                                    if (_id >= vl_size) 
                                        {
                                            vl_size += 16;
                                            varlist = ralloc(varlist, vl_size);  
                                        }
                                    
                                    _id++;
                                }
                                break;
                            
                            default:
                                continue;
                        }                   
                }
            else
                {
                     CON *con = &(ins->data.con);
                     printf("::: %s %s\n", data_types[con->datat], con->val);
                     char *cval = con->val;
                     switch (con->datat)
                        {
                            case _STRING_:
                                {
                                    if (con->val == NULL) continue;
                                    ID *table_value = fetch(&hm, cval, strlen(cval));
                                    if (table_value != NULL)
                                        {                                       
                                            bs->stream[i].data.con.index = table_value->index;
                                            if (_id >= vl_size) 
                                                {
                                                    vl_size += 16;
                                                    varlist = ralloc(varlist, vl_size);  
                                                }
                                        }
                                }
                                break;
                            
                            default:
                                continue;
                        }                   
                }
        }
        
    // total length = _id
    
    for (int i = 0; i < bs->streamln; ++i)
        {
            Instruction *isn = &(bs->stream[i]);
                    
             if (isn->isnt == __CMD)
                 {
                     enum _COMMAND_ cmd = isn->data.cmd.cmdt;
                     printf("       \t\t%s{%d}", cmdt_types[cmd], isn->data.cmd.index);
                     //printf(" %s, ", isn->data.cmd.val);
                     if (isn->data.cmd.val != "") printf(" %s, ", isn->data.cmd.val);
                     if (isn->data.cmd.flag != __NOFLAG__) printf(" %s, ", flags[isn->data.cmd.flag]);
                     //else printf("\n");
                     printf("\n");
                     //if ((cmd == _PUSH || cmd == _LOAD_SEQ || cmd == _CALL) && isn->data.cmd.val == "") printf("\n");
                     //printf("\n\n");
                     //else if (cmd == _SCOPE_START || cmd == _SCOPE_END || cmd == _JMP_IF_TRUE || cmd == _JMP_IF_FALSE || cmd == _STO_SEQ || cmd == _PROVIDE) printf("\n");
                 }
             else if (isn->isnt == __MEM)
                 {
                     
                 }
             else 
                 {
                     void *p = isn->data.con.val;
                     if (isn->data.con.datat == _INT_) printf("       \t\t%d ", (*(int *)p)); 
                     else if (isn->data.con.datat == _STRING_) printf("       \t\t%s{%d} ", (char *)p, isn->data.con.index);
                     if (isn->data.con.datat == _FLOAT_) printf("       \t\t%f ", (*(float *)p));
                     printf("%s, ", data_types[isn->data.con.datat]);
                     printf("\n");
                     
                     
                     //printf("\n\n");
                 } 
             //printf("\n"); 
        }
}

//static inline __attribute__((always_inline)) void cmd_proc(Hashmap *HM, REG *m_reg, REG *s_reg, CMD *cmd)
void cmd_proc(Hashmap *global, Hashmap *local, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int id)
{   
    CMD *cmd = &bs->stream[id].data.cmd;
    
    enum _COMMAND_ cmdt = cmd->cmdt;
    char *idval = cmd->val;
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
                loop_through(global, local, m_reg, s_reg, bs, bsi,  id + 1);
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
void con_proc(Hashmap *global, Hashmap *local, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int id)
{
    CON *con = &bs->stream[id].data.con;
    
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
    //Hashmap _local;
    //create_hashmap(&_local);
    
    for (int i = id; i < bs->streamln; ++i)
        {   
            Instruction ins = bs->stream[i];
            
            switch (ins.isnt)
                {
                    case __CMD: // global,local, m_reg, s_reg, bs, int id
                        cmd_proc(global, local, m_reg, s_reg, bs, bsi, i);
                        break;
                    case __CON:
                        con_proc(global, local, m_reg, s_reg, bs, bsi, i);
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
    debugp("helloooo");
    // we set up the global variables hashmap
    Hashmap *global = alloc(sizeof(Hashmap));
    create_hashmap(global);
    debugp("helloooo");
    Hashmap *local = alloc(sizeof(Hashmap));
    create_hashmap(local);
    debugp("helloooo");
    debugp("Going into variable_conversion");
    variable_conversion(bs, bsi);
    
    // main loop here
    //loop_through(&global, &local, &m_reg, &s_reg, bs, bsi, 0);
}