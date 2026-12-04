#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "src/vm/driver.h"

#include "coms/common.h"
#include "src/vm/vmcoms/vmcommon.h"

#include "src/vm/core/arena.h"
#include "src/vm/core/register.h"

#define REG_SCALE (1024l * 10l) 

void loop_through(Hashmap *global, void **varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi,  int id);


void **variable_conversion(ByteStream *bs, ByteStreamIndex *bsi)
{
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
                     switch (cmd->cmdt)
                        {
                            case _STO:
                                {
                                    if (cmd->val == NULL) continue;
                                    if (cmd->flag == __CONSUME__) continue;
                                    ID *fetched = fetch(&hm, cmd->val, strlen(cmd->val));
                                    if (fetched != NULL) 
                                        {                                                                                  
                                            int *id = alloc(sizeof(int));
                                            *id = fetched->index;
                                            bs->stream[i].data.cmd.index = *id;
                                            
                                            continue;
                                        }
                                
                                    int *id = alloc(sizeof(int));
                                    *id = _id;
                                    store(&hm, cmd->val, strlen(cmd->val), (void *)id, _INT_, _id);                                
                                    bs->stream[i].data.cmd.index = *id;
                                    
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
                                            int *id = alloc(sizeof(int));
                                            *id = fetched->index;
                                            bs->stream[i].data.cmd.index = *id;
                                            
                                            continue;
                                        }
                                    int *id = alloc(sizeof(int));
                                    *id = _id;
                                    store(&hm, cmd->val, strlen(cmd->val), (void *)id, _INT_, _id);
                                    bs->stream[i].data.cmd.index = *id;
                                    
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
                                            /*if (_id >= vl_size) 
                                                {
                                                    vl_size += 16;
                                                    varlist = ralloc(varlist, vl_size);  
                                                }*/
                                        }
                                    else
                                        {
                                            // minus one basically means that it has
                                            // no index stored
                                            bs->stream[i].data.con.index = -1;
                                        }
                                }
                                break;
                            
                            default:
                                continue;
                        }                   
                }
        }
        
    // basically, the idea is that we allocate
    // a pointer-to-pointer array and give each
    // variable an index to the pointer-to-pointer
    // array, which will contain a pointer to the
    // value of that variable.
    // its faster than using a hashmap for everything.
    // must be empty to begin with
    void **varlist = alloc(sizeof(uintptr_t) * _id + 1);
    
    // probably dont even need this
    /*int *vl_size = alloc(sizeof(int));
    *vl_size = _id + 1;*/
        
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
        
    return varlist;
}

// THANK YOU INTERNET
static inline uint64_t stringtoint(const char **cursor) {
    const char *p = *cursor;
    uint64_t val = 0;

    while ((unsigned)(*p - '0') <= 9) {
        val = val * 10 + (*p - '0');
        p++;
    }

    *cursor = p;
    return val;
}

// self-explanitory
static inline void sPUSH(REG *s_reg, void *val)
{
    s_reg->ptr++;
    if (s_reg->ptr >= REG_SCALE)
        {
            s_reg->ptr = 0;
        }
        
    s_reg->arr[s_reg->ptr] = val;
}

// we take the top item from the 's_reg' and append
// it onto 'm_reg' 
static inline void PUSH(REG *m_reg, REG *s_reg)
{
    void *s_reg_item = s_reg->arr[s_reg->ptr];
    
    m_reg->ptr++;
    if (m_reg->ptr >= REG_SCALE)
        {
            m_reg->ptr = 0;
        }
          
    m_reg->arr[m_reg->ptr] = s_reg_item;
}

static inline void STO_in_var(REG *m_reg, void **varlist, int index)
{
    // we simply take the top item from the main register
    // and set whatever pointer is stored there into the
    // variable list
    
    void *top_item = m_reg->arr[m_reg->ptr];
    varlist[index] = top_item;
}

static inline void STO__CONSUME__(REG *m_reg)
{
    // we want to take the previous item from the main stack
    // and store the item before that into that item.
    
    // like this:
    // *m_reg[top].address = *m_reg[top - 1].address
    
    VAR *prev = (VAR *)m_reg->arr[m_reg->ptr - 1];
    
    
    // though it depends on what the item is.
    // it __CONSUME__ was used, then it's most
    // likely a linker, so we check the type
    
    VAR *top = (VAR *)m_reg->arr[m_reg->ptr];
    
    switch(prev->datatype)
        {
            case _INT_:
                *((int *)top->val) = *((int *)prev->val);
                break;
            case _STRING_:
                top->val = strdup(prev->val);
                break;
            case _FLOAT_:
                *((float *)top->val) = *((float *)prev->val);
                break;
                
            /*case _LINKER_:
                // 9/10 times it will go here.
                // im not actually aware of any time it'd
                // be otherwise, tbh
                
                // so this is an opened hashmap.
                // specifically, the value it's holding
                void *top = curr->val;
                
                // the void pointer here is an address to
                // a VAR
                /*VAR *top_var = (VAR *)top;
                top_var->datatype = prev_item.datatype;
                switch (prev_item.datatype)
                    {
                        case _INT_:
                            *((int *)top_var->val) = *((int *)prev_item.val);
                            break;
                        case _FLOAT_:
                            *((float *)top_var->val) = *((float *)prev_item.val);
                            break;
                        case _STRING_:
                            top_var->val = strdup(prev_item.val);
                            break;
                    }
                break;*/
            
            default:
                // we'll put a generalized version here
                break;
        }
}

//static inline __attribute__((always_inline)) void cmd_proc(Hashmap *HM, REG *m_reg, REG *s_reg, CMD *cmd)
void cmd_proc(Hashmap *global, void **varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int id)
{   
    CMD *cmd = &bs->stream[id].data.cmd;
    
    enum _COMMAND_ cmdt = cmd->cmdt;
    char *idval = cmd->val;
    enum _FLAG_ flag = cmd->flag;
    int index = cmd->index;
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
                PUSH(m_reg, s_reg);
                break;
            case _CALL:
                break;
            
            case _STO:
                switch (flag)
                    {
                        case __CONSUME__:
                            STO__CONSUME__(m_reg);
                            break;
                        
                        default:
                            STO_in_var(m_reg, varlist, index);
                            break;
                    }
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
                //loop_through(global, local, m_reg, s_reg, bs, bsi,  id + 1);
                // honestly not really sure what to do here...
                // ill figure it out when the time comes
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
void con_proc(Hashmap *global, void **varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int id)
{
    CON *con = &bs->stream[id].data.con;
    
    VAR *var = alloc(sizeof(VAR));
    var->datatype = con->datat;
    var->val = con->val;
    
    switch (con->datat) 
        {
            case _INT_:
                sPUSH(s_reg, (void *)var);
                break;
            case _STRING_:
                sPUSH(s_reg, (void *)var);
                break;
            case _FLOAT_:
                sPUSH(s_reg, (void *)var);
                break;
        }
}

void loop_through(Hashmap *global, void **varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi,  int id)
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
                    case __CMD: // global, m_reg, s_reg, bs, int id
                        cmd_proc(global, varlist, m_reg, s_reg, bs, bsi, i);
                        break;
                    case __CON:
                        con_proc(global, varlist, m_reg, s_reg, bs, bsi, i);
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
    set_reg(&M_REG_BUCKET, &m_reg, REG_SCALE);
    
    // the side register or buffer
    REG s_reg;
    set_reg(&S_REG_BUCKET, &s_reg, REG_SCALE);
    
    // we set up the global variables hashmap
    Hashmap *global = alloc(sizeof(Hashmap));
    create_hashmap(global);
    
    // this converts normal variables into indexes
    // for fast access from a list, rather than
    // using a hashmap for everything
    void **varlist = variable_conversion(bs, bsi);
    
    // main loop here
    loop_through(global, varlist, &m_reg, &s_reg, bs, bsi, 0);
    
    /*void *vval = alloc(sizeof(void *) + sizeof(uint8_t));
    ((uint8_t *)vval)[0] = con->datat;
    vval = (uint8_t *)vval + sizeof(uint8_t);
    vval = con->val;*/
    
    VAR *var = varlist[0];
    enum _DATATYPE_ datatype = var->datatype;
    void *val = var->val;
    
    printf("\nLOADED VARIABLE:\nINDEX {0};\nTYPE {%s}\n WITH VALUE {%d}\n", data_types[datatype], *((int *)val));
}