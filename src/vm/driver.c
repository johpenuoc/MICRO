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

void loop_through(Hashmap *global, VAR *varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi,  int id);


VAR *variable_conversion(ByteStream *bs, ByteStreamIndex *bsi)
{
    Hashmap hm;
    create_hashmap(&hm);
    int _id = 1;
    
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
    VAR *varlist = alloc(sizeof(VAR) * _id + 1);
    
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
                     if (isn->data.con.datat == _INT_) printf("       \t\t%d{%d} ", (*(int *)p), isn->data.con.index); 
                     else if (isn->data.con.datat == _STRING_) printf("       \t\t%s{%d} ", (char *)p, isn->data.con.index);
                     if (isn->data.con.datat == _FLOAT_) printf("       \t\t%f{%d} ", (*(float *)p), isn->data.con.index);
                     printf("%s, ", data_types[isn->data.con.datat]);
                     printf("\n");
                     
                     
                     //printf("\n\n");
                 } 
             //printf("\n"); 
        }
        
    return varlist;
}

// self-explanitory
static inline void sPUSH(REG *s_reg, VAR *val)
{
    s_reg->arr[s_reg->ptr] = val;
    
    s_reg->ptr++;
    if (s_reg->ptr >= REG_SCALE)
        {
            s_reg->ptr = 0;
        }
}

// we take the top item from the 's_reg' and append
// it onto 'm_reg' 
static inline void PUSH(REG *m_reg, REG *s_reg)
{   
    m_reg->arr[m_reg->ptr] = s_reg->arr[s_reg->ptr - 1];
    
    m_reg->ptr++;
    if (m_reg->ptr >= REG_SCALE)
        {
            m_reg->ptr = 0;
        }
}

static inline void STO_in_var(REG *m_reg, VAR *varlist, int index)
{
    // we simply take the top item from the main register
    // and set whatever pointer is stored there into the
    // variable list
    //VAR top_item = m_reg->arr[m_reg->ptr - 1];
    
    /*VAR *idk = alloc(sizeof(VAR));
    *idk = *(m_reg->arr[m_reg->ptr - 1]);*/
    varlist[index] = *(m_reg->arr[m_reg->ptr - 1]);
}

static inline void STO__CONSUME__(REG *m_reg)
{
    // we want to take the previous item from the main stack
    // and store the item before that into that item.
    
    // like this:
    // *m_reg[top].address = *m_reg[top - 1].address
    
    //VAR *prev = m_reg->arr[m_reg->ptr - 1];
    
    
    // though it depends on what the item is.
    // it __CONSUME__ was used, then it's most
    // likely a linker, so we check the type
    
    //m_reg->arr[m_reg->ptr - 1] = m_reg->arr[m_reg->ptr - 2];
    m_reg->ptr--;
    
    /*switch(prev->datatype)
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
            
            default:
                // we'll put a generalized version here
                // (maybe, probably not though, actually)
                break;
        }*/
}

// LOAD automatically puts the variable on the side register (s_reg)
static inline void LOAD_fast_var(REG *s_reg, VAR *varlist, int index)
{    
    sPUSH(s_reg, &varlist[index]);
}

static inline void LOAD_hash()
{
    
}

static inline void apply_operation(VAR *item_1, VAR *item_2, VAR *result, enum _DATATYPE_ datatype, enum _COMMAND_ operation)
{
    switch (operation)
        {
            case _ADD:
                {
                    switch (datatype)
                        {
                            case _INT_:
                                result->val = alloc(sizeof(int));
                                *((int *)result->val) = *((int *)item_1->val) + *((int *)item_2->val);
                                result->datatype = _INT_;
                                break;
                                
                            case _FLOAT_:
                                result->val = alloc(sizeof(float));
                                *((float *)result->val) = *((float *)item_1->val) + *((float *)item_2->val);
                                result->datatype = _FLOAT_;
                                break;
                        }
                }
                break;
            
            case _SUB:
                {
                    switch (datatype)
                        {
                            case _INT_:
                                result->val = alloc(sizeof(int));
                                *((int *)result->val) = *((int *)item_1->val) - *((int *)item_2->val);
                                result->datatype = _INT_;
                                break;
                                
                            case _FLOAT_:
                                result->val = alloc(sizeof(float));
                                *((float *)result->val) = *((float *)item_1->val) - *((float *)item_2->val);
                                result->datatype = _FLOAT_;
                                break;
                        }
                }
                break;
            
            case _MUL:
                {
                    switch (datatype)
                        {
                            case _INT_:
                                result->val = alloc(sizeof(int));
                                *((int *)result->val) = *((int *)item_1->val) * *((int *)item_2->val);
                                result->datatype = _INT_;
                                break;
                                
                            case _FLOAT_:
                                result->val = alloc(sizeof(float));
                                *((float *)result->val) = *((float *)item_1->val) * *((float *)item_2->val);
                                result->datatype = _FLOAT_;
                                break;
                        }
                }
                break;
                
            case _DIV:
                {
                    switch (datatype)
                        {
                            case _INT_:
                                result->val = alloc(sizeof(int));
                                *((int *)result->val) = *((int *)item_1->val) / *((int *)item_2->val);
                                result->datatype = _INT_;
                                break;
                                
                            case _FLOAT_:
                                result->val = alloc(sizeof(float));
                                *((float *)result->val) = *((float *)item_1->val) / *((float *)item_2->val);
                                result->datatype = _FLOAT_;
                                break;
                        }
                }
                break;
        }
        
}

static inline void reg_OPERATION(REG *m_reg, REG *s_reg, enum _COMMAND_ operation)
{
    // we take the last two items in 
    // the main register and simply 
    // add them together
    
    // ==============================
    // OPERATION RESULT TYPES ARE 
    // BASED OFF OF THE ONE WITH THE
    // HIGHEST COMPLEXITY...
    // A.K.A FLOAT > INT
    // ==============================
    VAR *item_1 = m_reg->arr[m_reg->ptr - 2];
    VAR *item_2 = m_reg->arr[m_reg->ptr - 1];
    VAR *result = alloc(sizeof(VAR));
    
    enum _DATATYPE_ op_datatype;
    if (item_1->datatype == _FLOAT_ || item_2->datatype == _FLOAT_) op_datatype = _FLOAT_;
    else if (item_1->datatype != _STRING_ && item_2->datatype != _STRING_) op_datatype = _INT_;
    else
        {
            // later on, I will create a function which
            // appends a string onto the end of another
            // string, like how python does it
            // (string_1) + (string_2) = (string_1, "", string_2)
        }
    
    apply_operation(item_1, item_2, result, op_datatype, operation);
    
    // we automatically append it to the side register
    // because after every ADD is a PUSH
    sPUSH(s_reg, result);
    
}

//static inline __attribute__((always_inline)) void cmd_proc(Hashmap *HM, REG *m_reg, REG *s_reg, CMD *cmd)
void cmd_proc(Hashmap *global, VAR *varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int id)
{   
    CMD *cmd = &bs->stream[id].data.cmd;
    
    enum _COMMAND_ cmdt = cmd->cmdt;
    char *idval = cmd->val;
    enum _FLAG_ flag = cmd->flag;
    int index = cmd->index;
    switch (cmdt) 
        {
            case _ADD:
            case _SUB:
            case _MUL:
            case _DIV:
                reg_OPERATION(m_reg, s_reg, cmdt);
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
                if (index > 0) LOAD_fast_var(s_reg, varlist, index);
                else LOAD_hash();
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
void con_proc(Hashmap *global, VAR *varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int id)
{
    CON *con = &bs->stream[id].data.con;
    
    if (con->index > 0)
        {
            sPUSH(s_reg, &varlist[con->index]);
        }
    else
        {
            VAR *var = alloc(sizeof(VAR));
            var->datatype = con->datat;
            var->val = con->val;
            
            sPUSH(s_reg, var);
            
            /*switch (con->datat) 
                {
                    case _INT_:
                        sPUSH(s_reg, var);
                        break;
                    case _STRING_:
                        sPUSH(s_reg, var);
                        break;
                    case _FLOAT_:
                        sPUSH(s_reg, var);
                        break;
                }*/
        }
}

void loop_through(Hashmap *global, VAR *varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi,  int id)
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
    VAR *varlist = variable_conversion(bs, bsi);
    
    // main loop here
    loop_through(global, varlist, &m_reg, &s_reg, bs, bsi, 0);
    
    /*void *vval = alloc(sizeof(void *) + sizeof(uint8_t));
    ((uint8_t *)vval)[0] = con->datat;
    vval = (uint8_t *)vval + sizeof(uint8_t);
    vval = con->val;*/
    
    VAR var = varlist[4];
    enum _DATATYPE_ datatype = var.datatype;
    void *val = var.val;
    
    printf("\nLOADED VARIABLE:\nINDEX {1};\nTYPE {%s}\n WITH VALUE {%d}\n", data_types[datatype], *((int *)val));
}