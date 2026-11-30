#ifndef TOKEN_H
#define TOKEN_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

extern const char *ALPHA;
extern const char *TERM;
extern const char *MODE;

extern const char *type_names[];
extern const char *flags[];
extern const char *stack_type_names[];
extern const char *utypes[];
extern const char *cmdt_types[];
extern const char *isn_types[];
extern const char *data_types[];
extern const char *mem_types[];

enum _UTYPE_
{
    NODE, NODES
};

enum _FLAG_
{
    __NOFLAG__,
 
    __CONSUME__,
     
    __ADDEQ__, __SUBEQ__, __MULEQ__, __DIVEQ__,
    
    __IFELSE__,
    
    __FNCALL__, __CLCALL__, __CLFNCALL__, __INHERITS__,
    
    __GIVETOCLASS__, __CLASSASSIGN__
    
};

enum _COMMAND_
{
    _ADD, _SUB, _MUL, _DIV,
    
    _PUSH, _CALL, 
    
    _STO, _STO_SEQ, _PROVIDE, _STO_SEQUEL,
    
    _LOAD, _LOAD_SEQ,
    
    _SCOPE_START, _SCOPE_END,
    
    _INVERSE, _GT, _LT, _GTET, _LTET, _EQUIV,
    
    _JUMP_IF_TRUE, _JUMP_IF_FALSE, _JUMP,
    
    _CLASS_INIT,
    
    _IMPORT,
};


enum _TYPE_ 
{
    LPAREN, RPAREN, LBRACE, RBRACE,
    LBRACKET, RBRACKET, COMMA, DECIMAL, 
    COLON, SCOLON, ADD, SUB, STAR, DIV, 
    EQUAL, POWER, GTHAN, LTHAN,
    
    AND, OR, NOT, GOTO, UNTIL, IF, ELSE,
    RETURN,
    
    NUMBER, STRING, DEF_FN, DEF_CLS,
    
    EQUIVALENT, GTHAN_OR_EQUAL_TO,
    LTHAN_OR_EQUAL_TO, NOT_EQUAL_TO,
    INHERIT, METADATA, INIT,
    
    PACKAGE, PACKAGE_CALL,
    
    ADD_EQ, SUB_EQ, STAR_EQ, DIV_EQ,
    
    IDENTIFIER, COMMENT,
    
    PROGRAM, MEMORY, EXPRESSION, ASSIGNMENT, 
    FUNCTION_CALL, ARGUMENTS, ID_LINKER, FRACTIONAL,
    SCOPE, STATEMENT, CONDITION, GTOET, LTOET,
    LOOP, LIST, LIST_ACC, OPERATION, CLASS, INHERITS,
    META_SCOPE
};

// this is for bytestream defining functions and classes
// =====================================================

// =====================================================
// =====================================================


enum _DATATYPE_
{
    _INT_, _STRING_, _FLOAT_
};

typedef struct Token
{
    enum _TYPE_ type;
    char *stor;
    int len;
    int line;
    
} Token;
typedef struct List
{
    void *element;
    int length;
    
} List;

// ==============================
// ==============================

// a nodemaster can either be a single node --> [Node] at index one
// or it can hold multiple nodes --> [[Node][[Node_1][Node_2]][Node2]]

typedef struct TAG
{
    enum _UTYPE_ utype;
    union
    {
        struct
        {
            enum _TYPE_ type;
            char *stor;
        } Node;
        
        struct
        {
            enum _TYPE_ type;
            struct TAG *nodes;
            int nodeln;
        } Nodes;
        
    } UNION;
    
} NodeMaster;

// ===================================

enum _MEMTYPE_
{
    STACK, HASH, KEYL
};


typedef struct
{
    enum _MEMTYPE_ memt;
    union
    {
        int index;
        char *key;
        int keylistid;
        
    } loc;
    
} MEM;

typedef struct 
{
    enum _COMMAND_ cmdt;
    char *val;
    enum _FLAG_ flag;
    
} CMD;

typedef struct
{
    enum _DATATYPE_ datat;
    void *val;
    
} CON;


// CON means 'context'
// like giving a number, 5,
// and saying 'INT' after
enum _ISNTYPE_
{
    __CMD, __MEM, __CON
};

typedef struct
{
    enum _ISNTYPE_ isnt;
    union
    {
        CMD cmd;
        MEM mem;
        CON con;
        
    } data;
    
} Instruction;

typedef struct
{
    Instruction *stream;
    int streamln;
    size_t streamsz;
    
} ByteStream;

typedef struct
{
    ByteStream *bytestream;
    char **table;
    
    int len;
    size_t size;
     
} ByteStreamIndex;

typedef struct
{
    enum _DATATYPE_ type;
    union
    {
        char *string;
        int inum;
        float fnum;
        
    } data;
    
} Casted;

/*typedef struct __TAG
{
    bool is_master;
    union
        {
            struct
                {
                    struct __TAG *stream;
                    int streamln;
                    size_t streamsz;
                } ms;
                
            struct
                {
                    Instruction *stream;
                    int streamln;
                    size_t streamsz;
                } is;
        } UNION;
    
} ByteStream;*/

// ===================================

// this is a general memory stack
// its going to be used to simply 
// hold certain variables and 'stors'
// from different nodes
typedef struct
{
    enum _TYPE_ *types;
    int ln;
    size_t size;
    
} Genmem;

// ================================
// ================================
// ============ MEMORY ============

typedef struct
{
    void *heap;
    size_t size;
    size_t offset;
    
    size_t roffset;
    
} Heap;

typedef struct
{
    Heap *buckets;
    int boffset;
    
} Bucket;

extern Bucket bucket;

void reserve(long int *HEAP_SIZE);
void *alloc(size_t size);
void *ralloc(void *ptr, size_t size);
void hfree(Heap *heap);
void bfree();
void bafree();

void debugp(char *s);
bool is_in(const char *string, char c, int string_length);
bool only_numbers(char *string, int string_length);
enum _DATATYPE_ is_int_float(char *string);
enum _DATATYPE_ type(char *s);

int cast_to_int(char *string, int stop_id);
int special_cast_to_int(char *string, int stop_id);
float cast_to_float(char *string);
Casted convert(char *string, enum _DATATYPE_ type);

// int to string
char *its(int num);

#endif