#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "src/vm/driver.h"

#include "coms/common.h"
#include "src/vm/vmcoms/vmcommon.h"

#include "src/vm/core/arena.h"
#include "src/vm/core/register.h"

#define REG_SCALE (1024l * 10l) 


void loop_through(Hashmap *global, VAR *varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi);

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
                            case _LOAD:
                            case _STO_SEQ:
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
    //printf("sPUSHing: %d %s\n", *((int *)val->norm.val), data_types[val->norm.datatype]);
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
    varlist[index].norm.index = index;
    m_reg->ptr -= 1;
}

static inline void STO__EQ_with_index(REG *m_reg, VAR *varlist, int index, enum _FLAG_ flag)
{
    VAR *var1 = m_reg->arr[m_reg->ptr - 1];
    VAR *var2 = &varlist[index];
    var2->norm.index = index;
    float n1 = (var1->norm.datatype == _INT_) ? *((int *)var1->norm.val) : *((float *)var1->norm.val);
    float n2 = (var2->norm.datatype == _INT_) ? *((int *)var2->norm.val) : *((float *)var2->norm.val);
    switch (flag)
        {
            case __ADDEQ__:
                switch (var2->norm.datatype)
                    {
                        case _INT_:
                            *((int *)var2->norm.val) = (int)(n2 + n1);
                            break;
                        case _FLOAT_:
                            *((float *)var2->norm.val) = (float)(n2 + n1);
                            break;
                    }
                break;
            case __SUBEQ__:
                switch (var2->norm.datatype)
                    {
                       case _INT_:
                            *((int *)var2->norm.val) = (int)(n2 - n1);
                            break;
                       case _FLOAT_:
                            *((float *)var2->norm.val) = (float)(n2 - n1);
                            break;
                    }
                break;
            case __MULEQ__:
                switch (var2->norm.datatype)
                   {
                       case _INT_:
                            *((int *)var2->norm.val) = (int)(n2 * n1);
                            break;
                       case _FLOAT_:
                            *((float *)var2->norm.val) = (float)(n2 * n1);
                            break;
                    }
                  break;
            case __DIVEQ__:
                switch (var2->norm.datatype)
                    {
                       case _INT_:
                            *((int *)var2->norm.val) = (int)(n2 / n1);
                            break;
                       case _FLOAT_:
                            *((float *)var2->norm.val) = (float)(n2 / n1);
                            break;
                    }
                 break;
        }
}
static inline void STO__EQ_hash(REG *m_reg, VAR *var)
{
    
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
    // m_reg->ptr--;
    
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

    // to be stored into
    VAR *into = m_reg->arr[m_reg->ptr - 1];
    VAR *from = m_reg->arr[m_reg->ptr - 2];

    into->norm.val = from->norm.val;
    into->norm.datatype = from->norm.datatype;

    m_reg->ptr -= 2;
}

// LOAD automatically puts the variable on the side register (s_reg)
static inline void LOAD_fast_var(REG *m_reg, REG *s_reg, VAR *varlist, int index,  Hashmap *global, char *potential_var_name)
{
    // if nothing has been assigned, that means that
    // the variables isnt supposed to be on the varlist,
    // so we simply skip over it and load it via the
    // hashmap
    // if (((VAR)varlist[index]).norm.val == NULL)
        // {
            // ID *item = fetch(global, potential_var_name, strlen(potential_var_name));            
            // VAR *var = item->value;
            // sPUSH(s_reg, var);
        // }
    // else
        // {
            printf("INDEX: %d\n", index);
            if (&varlist[index] != NULL) sPUSH(s_reg, &varlist[index]);
            else debugp("WHATTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT");

            // m_reg->ptr -= 1;
        // }

}

static inline void LOAD_hash()
{
    
}

static inline void apply_operation(REG *m_reg, VAR *item_1, VAR *item_2, VAR *result, enum _DATATYPE_ datatype, enum _COMMAND_ operation)
{
    // m_reg->ptr -= 1;
    debugp("hellooooo anyoneeee?");
    
    float val_1 = (item_1->norm.datatype == _FLOAT_) ? *((float *)item_1->norm.val) : (float)(*((int *)item_1->norm.val));
    float val_2 = (item_2->norm.datatype == _FLOAT_) ? *((float *)item_2->norm.val) : (float)(*((int *)item_2->norm.val));
    
    printf("VAL_1: %f\n", val_1);
    printf("VAL_2: %f\n", val_2);

    switch (operation)
        {
            case _GT:
                result->norm.val = alloc(sizeof(int));
                result->norm.datatype = _INT_;
                if (val_1 > val_2) *((int *)result->norm.val) = 1;
                else *((int *)result->norm.val) = 0;
                return;
            case _LT:
                result->norm.val = alloc(sizeof(int));
                result->norm.datatype = _INT_;
                if (val_1 < val_2) *((int *)result->norm.val) = 1;
                else *((int *)result->norm.val) = 0;
                return;
            case _GTET:
                result->norm.val = alloc(sizeof(int));
                result->norm.datatype = _INT_;
                if (val_1 >= val_2) *((int *)result->norm.val) = 1;
                else *((int *)result->norm.val) = 0;
                return;
            case _LTET:
                result->norm.val = alloc(sizeof(int));
                result->norm.datatype = _INT_;
                if (val_1 <= val_2) *((int *)result->norm.val) = 1;
                else *((int *)result->norm.val) = 0;
                return;
            case _EQUIV:
                result->norm.val = alloc(sizeof(int));
                result->norm.datatype = _INT_;
                if (val_1 == val_2) *((int *)result->norm.val) = 1;
                else *((int *)result->norm.val) = 0;
                return;
            case _AND:
                result->norm.val = alloc(sizeof(int));
                result->norm.datatype = _INT_;
                if (val_1 && val_2) *((int *)result->norm.val) = 1;
                else *((int *)result->norm.val) = 0;
                return;
            case _OR:
                result->norm.val = alloc(sizeof(int));
                result->norm.datatype = _INT_;
                if (val_1 || val_2) *((int *)result->norm.val) = 1;
                else *((int *)result->norm.val) = 0;
                return;
            case _NET:
                result->norm.val = alloc(sizeof(int));
                result->norm.datatype = _INT_;
                if (val_1 != val_2) *((int *)result->norm.val) = 1;
                else *((int *)result->norm.val) = 0;
                return;
        }

    switch (datatype)
        {
            case _INT_:
                result->norm.val = alloc(sizeof(int));
                result->norm.datatype = _INT_;
                {
                    switch (operation)
                        {
                            case _ADD:
                                *((int *)result->norm.val) = (int)(val_1 + val_2);
                                break;
                            case _SUB:
                                *((int *)result->norm.val) = (int)(val_1 - val_2);
                                break;
                            case _MUL:
                                *((int *)result->norm.val) = (int)(val_1 * val_2);
                                break;
                            case _DIV:
                                if (val_2 == 0)
                                    {
                                        printf("Error: Cannot divide by zero.\n");
                                        exit(EXIT_FAILURE);
                                    }
                                *((int *)result->norm.val) = (int)(val_1 / val_2);
                                break;
                        }
                }
                break;
            case _FLOAT_:
                result->norm.val = alloc(sizeof(float));
                result->norm.datatype = _FLOAT_;
                {
                    switch (operation)
                        {
                            case _ADD:
                                *((float *)result->norm.val) = (val_1 + val_2);
                                break;
                            case _SUB:
                                *((float *)result->norm.val) = (val_1 - val_2);
                                break;
                            case _MUL:
                                *((float *)result->norm.val) = (val_1 * val_2);
                                break;
                            case _DIV:
                                printf("val1: %f, val2: %f, result: %f\n", val_1, val_2, (val_1 / val_2));
                                if (val_2 == 0.0f)
                                    {
                                        printf("Error: Cannot divide by zero.\n");
                                        exit(EXIT_FAILURE);
                                    }
                                *((float *)result->norm.val) = (val_1 / val_2);
                                break;
                        }
                }
                break;
        }
    
    //m_reg->ptr -= 1;
        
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
    debugp("whattttT");
    VAR *item_1 = m_reg->arr[m_reg->ptr - 2];
    VAR *item_2 = m_reg->arr[m_reg->ptr - 1];
    //m_reg->ptr -= 2;
    VAR *result = alloc(sizeof(VAR));
    
    enum _DATATYPE_ op_datatype;
    if (item_1->norm.datatype == _FLOAT_ || item_2->norm.datatype == _FLOAT_) op_datatype = _FLOAT_;
    else if (item_1->norm.datatype != _STRING_ && item_2->norm.datatype != _STRING_) op_datatype = _INT_;
    else
        {
            // later on, I will create a function which
            // appends a string onto the end of another
            // string, like how python does it
            // (string_1) + (string_2) = (string_1, "", string_2)
        }
    
    apply_operation(m_reg, item_1, item_2, result, op_datatype, operation);
    
    // we automatically append it to the side register
    // because after every ADD is a PUSH
    sPUSH(s_reg, result);
    
    // remember, whenever you do an operation or something,
    // the VM must 'consume' the values that it uses
    printf("CONSUMING -2 M_REG\n");
    //m_reg->ptr -= 2;
    m_reg->ptr -= 2;
}

static inline void reg_OPERATION__EQ(REG *m_reg, REG *s_reg, VAR *varlist, int index, enum _FLAG_ flag)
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
    //
    enum _COMMAND_ operation;
    switch (flag)
        {
            case __ADDEQ__:
                operation = _ADD;
                break;
            case __SUBEQ__:
                operation = _SUB;
                break;
            case __MULEQ__:
                operation = _MUL;
                break;
            case __DIVEQ__:
                operation = _DIV;
                break;
        }
    VAR *item_1 = m_reg->arr[m_reg->ptr - 1];
    VAR *item_2 = &varlist[index];
    
    enum _DATATYPE_ op_datatype;
    if (item_1->norm.datatype == _FLOAT_ || item_2->norm.datatype == _FLOAT_) op_datatype = _FLOAT_;
    else if (item_1->norm.datatype != _STRING_ && item_2->norm.datatype != _STRING_) op_datatype = _INT_;
    else
        {
            // later on, I will create a function which
            // appends a string onto the end of another
            // string, like how python does it
            // (string_1) + (string_2) = (string_1, "", string_2)
        }
    
    apply_operation(m_reg, item_2, item_1, item_2, op_datatype, operation);
    
    // we automatically append it to the side register
    // because after every ADD is a PUSH
    sPUSH(s_reg, item_2);
    
    // remember, whenever you do an operation or something,
    // the VM must 'consume' the values that it uses
    printf("CONSUMING -2 M_REG WITH EQ\n");
    // m_reg->ptr -= 2;
    m_reg->ptr -= 1;
}

//   f        *convert to true or false
static inline void convert_to_tf(REG *m_reg, REG *s_reg, VAR *var_1, VAR *var_2, enum _COMMAND_ cmdt)
{
    //m_reg->ptr -= 3;
    if ((var_1->norm.datatype == _INT_ || var_1->norm.datatype == _FLOAT_) && (var_2->norm.datatype == _INT_ || var_2->norm.datatype == _FLOAT_))
        {
            float i1 = (var_1->norm.datatype == _FLOAT_) ? *((float *)var_1->norm.val) : *((int *)var_1->norm.val);
            float i2 = (var_2->norm.datatype == _FLOAT_) ? *((float *)var_2->norm.val) : *((int *)var_2->norm.val);
            
            
            reg_OPERATION(m_reg, s_reg, cmdt);
        }
    else
        {
            printf("Comparing of _STRING_ to non-_STRING_ is invalid.\n");
            printf("Types: %s | %s\n", data_types[var_1->norm.datatype], data_types[var_2->norm.datatype]);
            exit(EXIT_FAILURE);
        }
}

static inline void JIFF(REG *m_reg, REG *s_reg, int jump_amnt, int *bytecode_address)
{
    // enum _COMMAND_ cmdt = (*((VAR *)m_reg->arr[m_reg->ptr - 1])).cmdt;
    // VAR *var_1 = m_reg->arr[m_reg->ptr - 3];
    // VAR *var_2 = m_reg->arr[m_reg->ptr - 2];
    // printf("JIFF val1: %s\n", cmdt_types[cmdt]);
    //printf("idk: %s\n", cmdt_types[var_1->cmdt]);
    // printf("JIFF val2: %d\n", *((int *)var_1->norm.val));
    // printf("JIFF val3: %f\n", *((float *)var_2->norm.val));
    // convert_to_tf(m_reg, s_reg, var_1, var_2, cmdt);

    printf("Evaluating ptr %d at bytecode_address %d\n", m_reg->ptr - 1, *bytecode_address);
    VAR *var = m_reg->arr[m_reg->ptr - 1];
    float i1 = (var->norm.datatype == _FLOAT_) ? *((float *)var->norm.val) : *((int *)var->norm.val);
    if (i1 == 0) *bytecode_address += jump_amnt;
    printf("After: %d %d\n", *bytecode_address, jump_amnt);
    // m_reg->ptr -= 1;
}

static inline void JIFT(REG *m_reg, REG *s_reg, int jump_amnt, int *bytecode_address)
{
    // enum _COMMAND_ cmdt = (*((VAR *)m_reg->arr[m_reg->ptr - 1])).cmdt;
    // VAR *var_1 = m_reg->arr[m_reg->ptr - 3];
    // VAR *var_2 = m_reg->arr[m_reg->ptr - 2];
    // printf("JIFF val1: %s\n", cmdt_types[cmdt]);
    //printf("idk: %s\n", cmdt_types[var_1->cmdt]);
    // printf("JIFF val2: %d\n", *((int *)var_1->norm.val));
    // printf("JIFF val3: %f\n", *((float *)var_2->norm.val));
    // convert_to_tf(m_reg, s_reg, var_1, var_2, cmdt);

    // printf("Evaluating ptr %d at bytecode_address %d\n", m_reg->ptr - 1, *bytecode_address);
    // VAR *var = m_reg->arr[m_reg->ptr - 1];
    // float i1 = (var->norm.datatype == _FLOAT_) ? *((float *)var->norm.val) : *((int *)var->norm.val);
    // if (i1 != 0) *bytecode_address -= jump_amnt;
    // printf("After: %d %d\n", *bytecode_address, jump_amnt);

    // WE ALWAYS JUMP BECAUSE WE HAVE TO GO BACK IN ORDER TO EVALUATE THE CONDITION AGAIN,
    // SO FOR FUTURE ME:::: CHANGE THIS TO A SIMPLE JUMP COMMAND, THATS IT, REMOVE THE TRUE
    // PART AS IT IS UNECESSARY
    debugp("before");
    *bytecode_address -= jump_amnt;
    debugp("after");
    // m_reg->ptr -= 1;
}

static inline void J(int jump_amnt, int *bytecode_address)
{
    *bytecode_address += jump_amnt;
}

static inline void STO_SEQ_list_2(REG *m_reg, REG *s_reg, int seq_amnt, VAR *varlist, int index,  char *var_name)
{
    VAR *list = &varlist[index];
    list->norm.index = index;
    if (list->norm.val == NULL)
        {
            list->norm.val = alloc(sizeof(VAR) * 10);
        }
    else
        {
            list->norm.val = ralloc(list->norm.val, sizeof(VAR) * 10);
        }
    list->norm.datatype = _VARLIST_;
    int list_id = 0;
    int list_size = 10;
    list->norm.len = seq_amnt;
    printf("Created list: %s\n", var_name);

    for (int i = seq_amnt - 1; i >= 0; --i)
        {
            VAR *var = m_reg->arr[m_reg->ptr - 1 - i];
            switch (var->norm.datatype)
                {
                    case _INT_:
                        {
                            // char *key = atoi(*((int *)var->norm.val));
                            // printf("Storing %d at %s\n", key, *((int *)var->norm.val));
                            // store(list_hm, key, sizeof(VAR), (void *)var, _VAR_, 0);

                            if (list_id >= list_size - 1)
                                {
                                    list_size *= 2;
                                    list->norm.val = ralloc(list, sizeof(VAR) * list_size);
                                }
                            ((VAR *)list->norm.val)[list_id] = *var;
                            printf("at index %d the number %d is stored\n", list_id, *((int *)var->norm.val));
                            list_id++;
                            // printf("storing %d at index %d in list %s\n", *((int *)var->norm.val), list_id, var_name);
                        }
                        break;

                    case _FLOAT_:
                        {

                            if (list_id >= list_size - 1)
                                {
                                    list_size *= 2;
                                    list->norm.val = ralloc(list, sizeof(VAR) * list_size);
                                }
                            ((VAR *)list->norm.val)[list_id] = *var;
                            list_id++;
                            // float buf = *((float *)var->norm.val);
                            // int len = snprintf(NULL, 0, "%g", buf);
                            // char *key = alloc(len + 1);
                            // snprintf(key, len + 1, "%g", buf);
                            // store(list_hm, key, sizeof(VAR), (void *)var, _VAR_, 0);
                        }
                        break;                           

                    case _STRING_:               
                        {

                            if (list_id >= list_size - 1)
                                {
                                    list_size *= 2;
                                    list->norm.val = ralloc(list, sizeof(VAR) * list_size);
                                }
                            char *key = (char *)var->norm.val;
                            printf("STO SEQ %s\n", key);
                            
                            ((VAR *)list->norm.val)[list_id] = *var;
                            list_id++;
                        }
                        break;

                    case _VARLIST_:
                        {
                            printf("at index %d a list is stored\n", list_id);
                            ((VAR *)list->norm.val)[list_id] = *var;
                            list_id++;
                            if (list_id >= list_size - 1)
                                {
                                    list_size *= 2;
                                    list->norm.val = ralloc(list, sizeof(VAR) * list_size);
                                }
                        }
                        break;                  
                }
        }
    m_reg->ptr -= seq_amnt;

    // printf("ACCESSING %s INDEX 0: %s\n", var_name, ((char *)((VAR *)varlist[index].norm.val)[1].norm.val));
}

static inline void STO_SEQ_list(Hashmap *global, REG *m_reg, int seq_amnt, char *var_name)
{
    printf("VAR NAME: %s\n", var_name);
    Hashmap *list_hm = alloc(sizeof(Hashmap));
    create_hashmap(list_hm);

    int list_size = 10;
    int list_id = 0;
    VAR *list = alloc(sizeof(VAR));
    list->norm.val = alloc(sizeof(VAR) * 10);
    list->norm.datatype = _VARLIST_;
    printf("RIGHT HEREEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEE %d %s\n", seq_amnt - 1, var_name);
    list->norm.len = seq_amnt - 1;

    printf("seq amnt: %d\n", seq_amnt);
    for (int i = seq_amnt - 1; i >= 0; --i)
        {
            VAR *var = m_reg->arr[m_reg->ptr - 1 - i];
            switch (var->norm.datatype)
                {
                    case _INT_:
                        {
                            // char *key = atoi(*((int *)var->norm.val));
                            // printf("Storing %d at %s\n", key, *((int *)var->norm.val));
                            // store(list_hm, key, sizeof(VAR), (void *)var, _VAR_, 0);
                            ((VAR *)list->norm.val)[list_id] = *var;
                            printf("at index %d the number %d is stored\n", list_id, *((int *)var->norm.val));
                            list_id++;
                            if (list_id >= list_size - 1)
                                {
                                    list_size *= 2;
                                    list->norm.val = ralloc(list, sizeof(VAR) * list_size);
                                }
                            // printf("storing %d at index %d in list %s\n", *((int *)var->norm.val), list_id, var_name);
                        }
                        break;

                    case _FLOAT_:
                        {
                            ((VAR *)list->norm.val)[list_id] = *var;
                            list_id++;
                            if (list_id >= list_size - 1)
                                {
                                    list_size *= 2;
                                    list->norm.val = ralloc(list, sizeof(VAR) * list_size);
                                }
                            // float buf = *((float *)var->norm.val);
                            // int len = snprintf(NULL, 0, "%g", buf);
                            // char *key = alloc(len + 1);
                            // snprintf(key, len + 1, "%g", buf);
                            // store(list_hm, key, sizeof(VAR), (void *)var, _VAR_, 0);
                        }
                        break;                           

                    case _STRING_:               
                        {
                            char *key = (char *)var->norm.val;
                            printf("STO SEQ %s\n", key);
                            
                            ((VAR *)list->norm.val)[list_id] = *var;
                            list_id++;
                            if (list_id >= list_size - 1)
                                {
                                    list_size *= 2;
                                    list->norm.val = ralloc(list, sizeof(VAR) * list_size);
                                }
                        }
                        break;    
                }
        }

    store(global, var_name, strlen(var_name), (void *)list, _VARLIST_, 0);

    // m_reg->ptr -= seq_amnt;

    debugp("Saved to hashmapppp");
}

static inline void LOAD_SEQ_(Hashmap *global, REG *m_reg, REG *s_reg, int seq_amnt, VAR *varlist)
{
    debugp("INSIDE LOAD_SEQ");
    char *key1 = (char *)m_reg->arr[m_reg->ptr - 1]->norm.val;
    ID *item = fetch(global, key1, strlen(key1));
    if (item == NULL)
        {
            printf("key1: %s\n", key1);
            // this means that the list isnt stored as a hashmap, and is just
            // a list of literals / variables
            VAR *m_reg_var = m_reg->arr[m_reg->ptr - 1];
            short int index = m_reg_var->norm.index;
            printf("INDEXXXXXXXXXXXXXXXXXXXXXX %d >%d<\n", index, *((int *)m_reg_var->norm.val));
            // printf("another index: %d\n", varlist[index].norm.index);
            printf("idk man: %s\n", data_types[m_reg_var->norm.datatype]);
            VAR *list;
            if (m_reg_var->norm.datatype == _VARLIST_)
                {
                    list = m_reg_var;
                }
            else list = &varlist[index];
            printf("initial datatype: %s\n", data_types[list->norm.datatype]);

            for (int i = seq_amnt - 2; i >= 0; --i)
                {
                    VAR *sub_var = m_reg->arr[m_reg->ptr - 2 - i];
                    int sub_index = *((int *)sub_var->norm.val);
                    printf("sub index: %d\n", sub_index);
                    list = &(((VAR *)list->norm.val)[sub_index]);
                    debugp("here?");
                    printf("subsequent datatype: %s\n", data_types[list->norm.datatype]);
                }
            // printf("THE TYPEEEE OF THE LOAD SEQ THINGY IS %s\n", data_types[list->norm.datatype]);
            // printf("the value is... %d\n", *((int *)list->norm.val));
            sPUSH(s_reg, list);
        }
    else
        {
            // linkers, basically
            debugp("nuffin to worry about");
            printf("key1: %s\n", key1);
            VAR *linker = alloc(sizeof(VAR));
            for (int i = 1; i < seq_amnt; ++i)
                {
                    VAR *var = m_reg->arr[m_reg->ptr - 1 - i];

                    switch (var->norm.datatype)
                        {
                            case _INT_:
                                int index = *((int *)var->norm.val);
                                VAR *list = item->value;
                                VAR *list_val = &(((VAR *)list->norm.val)[index]);

                                sPUSH(s_reg, list_val);
                                return;

                            case _STRING_:
                                debugp("inside str");
                                char *key2 = (char *)var->norm.val;

                                debugp("inside str");
                                printf("key2: %s\n", key2);
                                item = fetch((Hashmap *)item->value, key2, strlen(key2));

                                if (item == NULL) debugp("NULLLLLLLLLLLL");

                                debugp("inside str");

                                // printf("ITEM DATATYPE: %s\n", data_types[item->dtype]);
                                break;
                        }
                }

            // VAR *idk = item->value;
            // enum _DATATYPE_ dtype = idk->norm.datatype;
            // switch (dtype)
            //     {
            //         case _INT_:
            //             linker->norm.val = alloc(sizeof(int));
            //             *((int *)linker->norm.val) = *((int *)idk->norm.val);
            //             debugp("hit int");
            //             linker->norm.datatype = _INT_;  
            //             break;

            //         case _FLOAT_:
            //             linker->norm.val = alloc(sizeof(float));
            //             *((float *)linker->norm.val) = *((float *)idk->norm.val);
            //             linker->norm.datatype = _FLOAT_;  
            //             break;
                        
            //         case _STRING_:
            //             int len = strlen((char *)idk->norm.val) + 1;
            //             linker->norm.val = alloc(len);
            //             memcpy(linker->norm.val, idk->norm.val, len);
            //             linker->norm.datatype = _STRING_;
            //             break;
            //     }
            // printf("final value typeuhhh: %s\n", data_types[dtype]);
            // printf("final value pushing: %d\n", *((int *)linker->norm.val));
            sPUSH(s_reg, item->value);
        }
    debugp("do we exit??");
    m_reg->ptr -= seq_amnt;
}

static inline void LOAD_COPY_recur(VAR *var, VAR *m_reg_var)
{
    switch (m_reg_var->norm.datatype)
        {
            case _INT_:
                var->norm.val = alloc(sizeof(int));
                *((int *)var->norm.val) = *((int *)m_reg_var->norm.val);
                var->norm.datatype = m_reg_var->norm.datatype;
                printf("INT value: %d\n", *((int *)var->norm.val));
                break;
            case _FLOAT_:
                var->norm.val = alloc(sizeof(float));
                *((float *)var->norm.val) = *((float *)m_reg_var->norm.val);
                var->norm.datatype = m_reg_var->norm.datatype;
                break;
            case _STRING_:
                size_t len = strlen((char *)m_reg_var->norm.val) + 1;
                var->norm.val = alloc(len);
                memcpy((char *)var->norm.val, (char *)m_reg_var->norm.val, len);
                var->norm.datatype = m_reg_var->norm.datatype;
                break;
            case _VARLIST_:
                var->norm.len = m_reg_var->norm.len;
                var->norm.datatype = m_reg_var->norm.datatype;
                var->norm.index = m_reg_var->norm.index;

                var->norm.val = alloc(sizeof(VAR) * m_reg_var->norm.len);
                debugp("going into little loop");
                printf("%d\n", m_reg_var->norm.len);
                for (int i = 0; i < m_reg_var->norm.len; ++i)
                    {
                        LOAD_COPY_recur(&(((VAR *)var->norm.val)[i]), &((((VAR *)m_reg_var->norm.val)[i])));
                        switch (((VAR *)m_reg_var->norm.val)[i].norm.datatype)
                            {
                                case _VARLIST_:
                                    printf("hit varlist\n");
                                    break;
                                default:
                                    printf("value being stored %d\n", *((int *)((VAR *)m_reg_var->norm.val)[i].norm.val));
                                    break;
                            }
                        // printf("value being stored %d\n", *((int *)((VAR *)m_reg_var->norm.val)[i].norm.val));
                    }
                // var->norm.index = m_reg_var->norm.index;
                // printf("INSIDE LIST VALUE: %d\n\n\n\n\n\n\n", *((int *)(((VAR *)var->norm.val)[1].norm.val)));

                break;
        }
}

static inline void LOAD_COPY(REG *m_reg, REG *s_reg, VAR *varlist, int index, int m_reg_ptr_offset)
{
    VAR *var = &varlist[index];
    debugp("in load copy...");
    VAR *m_reg_var = m_reg->arr[m_reg->ptr - 1];

    var->norm.datatype = m_reg_var->norm.datatype;
    var->norm.index = index;
    
    LOAD_COPY_recur(var, m_reg_var);
    debugp("right before");
    // printf("after load copy thingggggggyyyyyyyyyyyyy %s %d %d\n", data_types[var->norm.datatype], var->norm.len, *((int *)(((VAR *)var->norm.val)[0].norm.val)));

    m_reg->ptr -= 1;
}

static inline void CALL_fn(REG *m_reg, REG *s_reg, VAR *varlist, Hashmap *global, ByteStreamIndex *bsi, int func_index)
{
    ByteStream *bs = &bsi->bytestream[func_index];
    VAR *fn_varlist = variable_conversion(bs, bsi);
    debugp("completed variable conversions");
    
    // this is to just copy over variables into the arguments for the function
    Instruction *ins = &bs->stream[0];
    bool end = false;
    int i = 0;
    debugp("finalized instructions");
    while (!end)
        {
            if (ins->isnt == __CMD)
                {
                    CMD *cmd = &((bs->stream[i]).data.cmd);
                    printf("cmd: %s\n", cmdt_types[cmd->cmdt]);
                    
                    char *cmd_val = cmd->val;
                    enum _FLAG_ flag = cmd->flag;
                    int index = cmd->index;
                    
                    switch (cmd->cmdt)
                        {
                            case _SCOPE_START:
                                end = true;
                                break;

                            case _LOAD:
                                LOAD_COPY(m_reg, s_reg, fn_varlist, index, 0);
                                break;
                        }
                }
            else
                {
                    
                }

            i++;
        }
    printf("\033[31mENTERING FUNCTION\033[0m\n");
    loop_through(global, fn_varlist, m_reg, s_reg, bs, bsi);

    // VAR *var = &fn_varlist[3];
    // switch (var->norm.datatype)
    //     {
    //         case _INT_:
    //             printf("\033[1;31my: %d\033[0m\n", *((int *)var->norm.val));
    //             break;
    //         case _FLOAT_:
    //             printf("\033[1;31my: %f\033[0m\n", *((float *)var->norm.val));
    //             break;
    //     }
    // printf("\033[1;31my: %d\033[0m\n", *((int *)var->norm.val));
    
}

static inline void CREATE_CLASS(REG *m_reg, REG *s_reg, int class_index)
{
    debugp("CREATING CLASS");
    VAR *class_index_var = alloc(sizeof(VAR));
    debugp("here");
    class_index_var->norm.val = alloc(sizeof(int));
    *((int *)class_index_var->norm.val) = class_index;

    debugp("here");
    class_index_var->norm.datatype = _INT_;

    debugp("here");
    sPUSH(s_reg, class_index_var);

    debugp("here");
    PUSH(m_reg, s_reg);
    debugp("CREATION OF CLASS COMPLETED");
}

static inline void INIT_CLASS(ByteStreamIndex *bsi, int class_index, Hashmap *global, REG *m_reg, REG *s_reg, char *class_var_name)
{
    ByteStream *classbs = &bsi->bytestream[class_index];

    // char *class_name = classbs->stream[0].data.cmd.val;
    VAR *class_varlist = variable_conversion(classbs, bsi);
    class_varlist[0].norm.val = class_var_name;
    class_varlist[0].norm.datatype = _STRING_;

    // ID *class_id = fetch(global, class_name, strlen(class_name) + 1);
    // Hashmap *real_class_hm = (Hashmap *)class_id->value;
    loop_through(global, class_varlist, m_reg, s_reg, classbs, bsi);
}

static inline void STO_in_hashmap(Hashmap *global, VAR *varlist, REG *m_reg, char *str_id)
{
    // index 0 has the class' hashmap data (its key name, basically)
    VAR *class_info = &varlist[0];
    char *class_name = class_info->norm.val;
    debugp("do we at least get to there");
    printf("class name: %s\n", class_name);
    ID *class_id = fetch(global, class_name, strlen(class_name));
    debugp("asdkjfhakjlshdf");
    if (class_id == NULL) debugp("yeah its null broskie");
    Hashmap *class_hm = class_id->value;
    debugp("sdddd");
    if (class_id == NULL) debugp("gotta be kidding meh");
    
    VAR *value = m_reg->arr[m_reg->ptr - 1];
    store(class_hm, str_id, strlen(str_id), (void *)value, _VAR_, 0);

    m_reg->ptr -= 1;
}

static inline void STORE_CLASS(ByteStreamIndex *bsi, Hashmap *global, REG *m_reg, REG *s_reg, char *class_var_name)
{
    Hashmap *classhm = alloc(sizeof(Hashmap));
    create_hashmap(classhm);
    int class_index = *((int *)(m_reg->arr[m_reg->ptr - 1]->norm.val));

    // char *key = its(class_index);
    int key_size = strlen(class_var_name);
    printf("storing class %s<------------------------\n", class_var_name);
    store(global, class_var_name, key_size, (void *)classhm, _HM_, 0);
    
    INIT_CLASS(bsi, class_index, global, m_reg, s_reg, class_var_name);    
}


static inline void inherit_into_class(ByteStreamIndex *bsi, Hashmap *global, REG *m_reg, REG *s_reg, VAR *varlist, int index)
{
    VAR *inhr_class_var = alloc(sizeof(VAR));
    inhr_class_var->norm.val = alloc(sizeof(int));
    *((int *)inhr_class_var->norm.val) = index;
    inhr_class_var->norm.datatype = _INT_;
    sPUSH(s_reg, inhr_class_var);
    PUSH(m_reg, s_reg);
    char *class_inhr_from_name = bsi->table[index];
    Hashmap *main_class_hm = fetch(global, varlist[0].norm.val, strlen(varlist[0].norm.val))->value; 
    STORE_CLASS(bsi, main_class_hm, m_reg, s_reg, class_inhr_from_name);    
}

static inline void INVERSE_(REG *m_reg, REG *s_reg)
{
    VAR *var = m_reg->arr[m_reg->ptr - 1];

    VAR *new_var = alloc(sizeof(VAR));
    new_var->norm.datatype = var->norm.datatype;
    new_var->norm.index = var->norm.index;

    switch (var->norm.datatype)
        {
            case _INT_:
                new_var->norm.val = alloc(sizeof(int));
                *((int *)new_var->norm.val) = *((int *)var->norm.val);

                printf("INVERSE (prev) VAL: %d\n", *((int *)new_var->norm.val));

                if (*((int *)new_var->norm.val) != 0) *((int *)new_var->norm.val) = 0;
                else *((int *)new_var->norm.val) = 1;
                printf("INVERSE (post) VAL: %d\n", *((int *)new_var->norm.val));
                break;

            case _FLOAT_:
                new_var->norm.val = alloc(sizeof(float));
                *((float *)new_var->norm.val) = *((float *)var->norm.val);

                if (*((float *)new_var->norm.val) != 0) *((float *)new_var->norm.val) = 0;
                else *((float *)new_var->norm.val) = 1;
                break;

            case _STRING_:
                size_t len = strlen((char *)var->norm.val) + 1;
                new_var->norm.val = alloc(len);
                memcpy((char *)new_var->norm.val, (char *)var->norm.val, len);
                break;
        }

    sPUSH(s_reg, new_var);
}


//static inline __attribute__((always_inline)) void cmd_proc(Hashmap *HM, REG *m_reg, REG *s_reg, CMD *cmd)
void cmd_proc(Hashmap *global, VAR *varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int *bytecode_address)
{   
    CMD *cmd = &(bs->stream[*bytecode_address].data.cmd);
    
    enum _COMMAND_ cmdt = cmd->cmdt;
    char *cmd_val = cmd->val;
    enum _FLAG_ flag = cmd->flag;
    int index = cmd->index;
    //printf("> %s", cmdt_types[cmdt]);
    printf("m_reg[PTR] %d\n", m_reg->ptr);

    bool in_storing_sequence = false;
    for (int i = 0; i < m_reg->ptr; ++i)
        {
            // printf("> %d\n", i);
            VAR *v = m_reg->arr[i];
            switch (v->norm.datatype)
                {
                    case _INT_:
                        printf("m_reg[%d] %d %s\n", i, *((int *)v->norm.val), data_types[v->norm.datatype]);
                        break;
                    
                    case _FLOAT_:
                        printf("m_reg[%d] %f %s\n", i, *((float *)v->norm.val), data_types[v->norm.datatype]);
                        break;
                        
                    case _STRING_:
                        printf("m_reg[%d] %s %s\n", i, (char *)v->norm.val, data_types[v->norm.datatype]);
                        break;

                    default:
                        printf("m_reg[%d] LIST\n", i);
                        break;
                }
        }
    debugp("idk man");
    // printf("COMMAND: %s %d/%s %d\n", cmdt_types[cmdt], *((int *)cmd_val), (char *)cmd_val, index);
    switch (cmdt) 
        {
            case _ADD:
            case _SUB:
            case _MUL:
            case _DIV:
            case _GT:
            case _LT:
            case _GTET:
            case _LTET:
            case _EQUIV:
            case _AND:
            case _OR:
            case _NET:
                debugp("please");
                reg_OPERATION(m_reg, s_reg, cmdt);
                break;
            
            case _PUSH:
                PUSH(m_reg, s_reg);
                break;
            case _CALL:
                switch (flag)
                    {
                        case __FNCALL__:
                            CALL_fn(m_reg, s_reg, varlist, global, bsi, atoi(cmd_val));
                            break;
                        case __INHERITS__:
                            inherit_into_class(bsi, global, m_reg, s_reg, varlist, atoi(cmd_val));
                            break;
                    }
                break;
            
            case _STO:
                switch (flag)
                    {
                        case __CONSUME__:
                            STO__CONSUME__(m_reg);
                            break;

                        case __ADDEQ__:
                        case __SUBEQ__:
                        case __MULEQ__:
                        case __DIVEQ__:
                            reg_OPERATION__EQ(m_reg, s_reg, varlist, index, flag);
                            break;

                        case __CLASSASSIGN__:
                            STORE_CLASS(bsi, global, m_reg, s_reg, cmd_val);
                            break;
                        
                        default:
                            debugp("LALALALLALALALALLALA");
                            if (varlist[0].norm.val == NULL) STO_in_var(m_reg, varlist, index); 
                            else
                                {
                                    debugp("storing in hashmap thingy");
                                    STO_in_hashmap(global, varlist, m_reg, cmd_val);
                                }
                            break;
                    }
                break;
            case _STO_SEQ:
                {
                    CMD *next_cmd = &(bs->stream[*bytecode_address + 1].data.cmd);
                    if (next_cmd->cmdt == _PROVIDE)
                        {
                            int seq_amnt = atoi(next_cmd->val);
                            // STO_SEQ_list(global, m_reg, seq_amnt, cmd_val);
                            STO_SEQ_list_2(m_reg, s_reg, seq_amnt, varlist, index, cmd_val);
                        }
                }
                break;
            case _PROVIDE:
                break;
            case _STO_SEQUEL:
                in_storing_sequence = true;
                debugp("IN STORING SEQUENCEEEEEEEE");
                break;
            
            case _LOAD:
                // if (cmd_val != NULL && cmd_val != "" && index > 0) LOAD_fast_var(m_reg, s_reg, varlist, index,  global, cmd_val);
                // else if (index > 0) LOAD_fast_var(m_reg, s_reg, varlist, index,  global, NULL);
                // if (index > 0)
                if (varlist[index].norm.val != NULL) LOAD_fast_var(m_reg, s_reg, varlist, index,  global, cmd_val);
                else LOAD_hash();
                break;
            case _LOAD_SEQ:
                LOAD_SEQ_(global, m_reg, s_reg, atoi(cmd_val), varlist);
                break;
            
            case _SCOPE_START:
                //loop_through(global, local, m_reg, s_reg, bs, bsi,  id + 1);
                // honestly not really sure what to do here...
                // ill figure it out when the time comes
                break;
            case _SCOPE_END:
                debugp("scope end");
                break;
            
            case _INVERSE:
                INVERSE_(m_reg, s_reg);
                break;
                       
            case _JUMP_IF_TRUE:
                // printf("INDEX i: %d\n", *((int *)varlist[5].norm.val));
                JIFT(m_reg, s_reg, atoi(cmd_val), bytecode_address);
                break;
            case _JUMP_IF_FALSE:
                // printf("CMD VAL: %d\n", *((int *)cmd_val));
                JIFF(m_reg, s_reg, atoi(cmd_val), bytecode_address);
                break;
            case _JUMP:
                J(atoi((char *)cmd_val), bytecode_address);
                break;
            
            case _CLASS_INIT:
                CREATE_CLASS(m_reg, s_reg, atoi(cmd_val));
                break;
            case _IMPORT:
                break;
        }
    
    printf("\n");
}

//static inline __attribute__((always_inline)) 
void con_proc(Hashmap *global, VAR *varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi, int *bytecode_address)
{
    CON *con = &bs->stream[*bytecode_address].data.con;
    printf("CON hit con\n");
    if (con->index > 0 && fetch(global, (char *)con->val, strlen((char *)con->val)) == NULL)
        {
            sPUSH(s_reg, &varlist[con->index]);
        }
    else
        {
            // if (varlist[con->index].norm.val != NULL)  { sPUSH(s_reg, &varlist[con->index]); return; }
            VAR *var = alloc(sizeof(VAR));
            var->norm.datatype = con->datat;
            var->norm.val = con->val;
            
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

void loop_through(Hashmap *global, VAR *varlist, REG *m_reg, REG *s_reg, ByteStream *bs, ByteStreamIndex *bsi)
{        
    int bytecode_address = 0;
    while (bytecode_address < bs->streamln)
        {
            Instruction ins = bs->stream[bytecode_address];
            
            switch (ins.isnt)
                {
                    case __CMD: // global, m_reg, s_reg, bs, int id
                        printf("\033[32m\tCMD: %s\033[0m\n", cmdt_types[ins.data.cmd.cmdt]);
                        cmd_proc(global, varlist, m_reg, s_reg, bs, bsi, &bytecode_address);
                        debugp("after cmd_proc");
                        break;
                    case __CON:
                        printf("\033[1;32m\tCON: %s\033[0m\n", data_types[ins.data.con.datat]);
                        con_proc(global, varlist, m_reg, s_reg, bs, bsi, &bytecode_address);
                        break;
                    case __MEM:
                        printf("\n-->Hit MEM<--\n");
                        exit(EXIT_FAILURE);
                        break;
                        
                    default:
                        __builtin_unreachable();
                }
            bytecode_address++;
        }
    debugp("ended");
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
    loop_through(global, varlist, &m_reg, &s_reg, bs, bsi);

    debugp("do we reach here");
    
    /*void *vval = alloc(sizeof(void *) + sizeof(uint8_t));
    ((uint8_t *)vval)[0] = con->datat;
    vval = (uint8_t *)vval + sizeof(uint8_t);
    vval = con->val;*/
    
    VAR _var = varlist[4];
    enum _DATATYPE_ datatype = _var.norm.datatype;
    void *val = _var.norm.val;
    
    // ID *item = fetch(global, "my_list", 7);
    // VAR *list = item->value;
    printf("\n");
    printf("LOGGED: %d\n", *((int *)varlist[4].norm.val));
    for (int i = 0; i < 4; ++i)
        {
            VAR var = ((VAR *)_var.norm.val)[i];
            printf("type: %s\n", data_types[var.norm.datatype]);
            switch (var.norm.datatype)
                {
                    case _INT_:
                        printf("my_list[%d]: %d\n", i, *((int *)var.norm.val));
                        break;

                    case _STRING_:
                        printf("my_list[%d]: %s\n", i, (char *)var.norm.val);
                        break;

                    case _VARLIST_:
                        VAR *_list = var.norm.val;
                        printf("\n");
                        for (int i = 0; i < 2; ++i)
                            {
                                VAR _var = _list[i];
                                switch (_var.norm.datatype)
                                    {
                                        case _STRING_:
                                            printf("Inside list: %d -> %s\n", i, (char *)_var.norm.val);
                                            break;

                                        case _INT_:
                                            printf("Inside list: %d -> %d\n", i, *((int *)_var.norm.val));
                                            break;
                                    }
                                    
                            }
                        printf("\n");
                        break;
                }
        }
    // printf("\nLOADED VARIABLE:\nINDEX {1};\nTYPE {%s}\n WITH VALUE {%d}\n", data_types[datatype], *((int *)val));
}
