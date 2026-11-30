#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdint.h>


// this should be changed depending on the size of the file
#define HEAP_INCRIMENTS 1024 * 64
// there can only be 10 buckets, so in total
// there is a hard limit of 10Kb of memory
#define HEAP_BUCKETS 10

long int heap_incr;

char *ALPHA = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_\"!=+-/*^&|@~<>";
char *TERM = "(){}[],.:;+-*/=^><!?";
char *MODE = "\"#";

enum _UTYPE_
{
    NODE, NODES
};
const char *utypes[] = {
    "NODE", "NODES"
};

enum _FLAG_
{
    __NOFLAG__,
 
    __CONSUME__,
     
    __ADDEQ__, __SUBzEQ__, __MULEQ__, __DIVEQ__,
    
    __IFELSE__,
    
    __FNCALL__, __CLCALL__, __CLFNCALL__, __INHERITS__,
    
    __GIVETOCLASS__, __CLASSASSIGN__
    
};
const char *flags[] = 
{
    "__NOFLAG__",
    
    "__CONSUME__", 
    
    "__ADDEQ__", "__SUBEQ__", "__MULEQ__", "__DIVEQ__",
    
    "__IFELSE__",
    
    "__FNCALL__", "__CLCALL__", "__CLFNCALL__", "__INHERITS__",
    
    "__GIVETOCLASS__", "__CLASSASSIGN__"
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
const char *cmdt_types[] = 
{
    "ADD", "SUB", "MUL", "DIV",
    
    "PUSH", "CALL", 
    
    "STO", "STO_SEQ", "PROVIDE", "STO_SEQUEL",
    
    "LOAD", "LOAD_SEQ",
    
    "SCOPE_START", "SCOPE_END",
    
    "INVERSE", "GREATER_THAN", "LESS_THAN", "GT_EQUAL", "LT_EQUAL", "EQUIVALENT",
    
    "JUMP_IF_TRUE", "JUMP_IF_FALSE", "JUMP",
    
    "CLASS_INIT",
    
    "IMPORT"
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
const char *type_names[] = {
    "LPAREN", "RPAREN", "LBRACE", "RBRACE",
    "LBRACKET", "RBRACKET", "COMMA", "DECIMAL", 
    "COLON", "SCOLON", "ADD", "SUB", "STAR", "DIV", 
    "EQUAL", "POWER", "GTHAN", "LTHAN",
    
    "AND", "OR", "NOT", "GOTO", "UNTIL", "IF", "ELSE",
    "RETURN",
    
    "NUMBER", "STRING", "DEF_FN", "DEF_CLS",
    
    "EQUIVALENT", "GTHAN_OR_EQUAL_TO",
    "LTHAN_OR_EQUAL_TO", "NOT_EQUAL_TO",
    "INHERIT", "METADATA", "INIT",
    
    "PACKAGE", "PACKAGE_CALL",
    
    "ADD_EQ", "SUB_EQ", "STAR_EQ", "DIV_EQ",
    
    "IDENTIFIER", "COMMENT",
    
    "PROGRAM", "MEMORY", "EXPRESSION", "ASSIGNMENT", 
    "FUNCTION_CALL", "ARGUMENTS", "ID_LINKER", "FRACTIONAL",
    "SCOPE", "STATEMENT", "CONDITION", "GTOET", "LTOET",
    "LOOP", "LIST", "LIST_ACC", "OPERATION", "CLASS", "INHERITS",
    "META_SCOPE"

};

// this is for bytestream defining functions and classes
// =====================================================

// =====================================================
// =====================================================


enum _DATATYPE_
{
    _INT_, _STRING_, _FLOAT_
};
const char *data_types[] = {
    "INT", "STRING", "FLOAT"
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

/*typedef struct
{
    enum _DATATYPE_ dtype;
    union
    {
        char *string;
        int *inum;
        double *fnum;
    } val;
    
} ARG;

typedef struct 
{
    enum _COMMAND_ cmdtype;
    Arg *args;
    int argln;
    size_t argsz;
} CMD;*/


// ===================================

enum _MEMTYPE_
{
    STACK, HASH, KEYL
};
const char *mem_types[] = {
    "STACK", "HASH", "KEYL"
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
const char *isn_types[] = {
    "__CMD", "__MEM", "__CON"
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

Bucket bucket;

void hfree(Heap *heap);

void reserve(long int *HEAP_SIZE)
{
    heap_incr = *HEAP_SIZE * sizeof(Token) * sizeof(NodeMaster) * sizeof(Instruction);
    printf("%lu, %d, %d, %d\n", heap_incr, sizeof(Token), sizeof(NodeMaster), sizeof(ByteStream));
    
    Heap heap;
    heap.size = heap_incr;
    heap.heap = malloc(heap.size);
    heap.offset = 0;
    heap.roffset = 0;
    
    bucket.boffset = 0;
    bucket.buckets = calloc(HEAP_BUCKETS, sizeof(Heap));
    bucket.buckets[bucket.boffset] = heap;
}

void *alloc(size_t size)
{   
    // check if its been initalised
    if (bucket.buckets == NULL) return NULL;

    Heap *heap = &bucket.buckets[bucket.boffset];
    
    // check if its been initalised
    if (heap->heap == NULL) return NULL;

    // we check 'pad' the alloc_size
    //            the extra one is a 'header' that stores the size of the data
    size_t alloc_size = (size + 7) - ((size + 7) % 8) + 8;

    void *ptr;
    // check if there's enough room
    if (heap->offset + alloc_size > heap->size)
        {
            // we create a new bucket
            /*Heap new_heap;
            new_heap.size = heap_incr;
            new_heap.heap = malloc(new_heap.size);
            new_heap.offset = alloc_size;
            new_heap.roffset = alloc_size;*/
            bucket.boffset++;
            // we quickly check if there are too many buckets.
            // if so, we start overwriting the first bucket
            //             -- wrap around --
            if (bucket.boffset + 1 > HEAP_BUCKETS) bucket.boffset = 0;
            
            Heap *next_heap = &bucket.buckets[bucket.boffset];
            if (next_heap->heap == NULL) //if (next_heap->heap != NULL) hfree(&bucket.buckets[bucket.boffset]);    
                {
                    next_heap->size = heap_incr;
                    next_heap->heap = malloc(next_heap->size);
                    next_heap->offset = 0;
                    next_heap->roffset = 0;
                    
                    bucket.buckets[bucket.boffset] = *next_heap;
                }
            else
                {
                    next_heap->offset = 0;
                    next_heap->roffset = 0;
                }
            
            heap = next_heap;
        }
        
    
    ptr = (void *)&((uint8_t *)heap->heap)[heap->offset];
    
    // we store the size of the data
    *(size_t *)ptr = size;
    ptr = (uint8_t *)ptr + sizeof(size_t);
    
    heap->offset += alloc_size;
    heap->roffset = alloc_size;
    
    return (void *)ptr;
}

void *ralloc(void *ptr, size_t size)
{
    if (ptr == NULL) return alloc(size);
    
    ptr = (uint8_t *)ptr - sizeof(size_t);
    
    Heap *heap = &bucket.buckets[bucket.boffset];
    size_t prev_size = *(size_t *)ptr;
    size_t copy_size = (prev_size < size) ? prev_size : size;
    
    // the pointer is at the end of the memory, so
    // we simply just increase its space
    if ((void *)ptr == (void *)&((uint8_t *)heap->heap)[heap->offset - heap->roffset])
        {
            int tmp = bucket.boffset;
            heap->offset -= heap->roffset;
            void *new_ptr = alloc(size);
            
            if (tmp != bucket.boffset) 
                {
                    heap->offset += heap->roffset;
                    
                    //size_t alloc_size = (size + 7) - ((size + 7) % 8);
                    memcpy(new_ptr, (uint8_t *)ptr + sizeof(size_t), copy_size);
                    // idk
                }
            
            // the memory is already copied over because
            // we're using the same space
            return new_ptr;
        }
    
    void *new_ptr = alloc(size);
    
    //size_t alloc_size = (size + 7) - ((size + 7) % 8);
    // we get the header which contains the previous size
    memcpy(new_ptr, (uint8_t *)ptr + sizeof(size_t), copy_size);
    
    return new_ptr;
}

void hfree(Heap *heap)
{
    free(heap->heap);
    
    heap->heap = NULL;
    heap->offset = 0;
    heap->size = 0;
    
    heap->roffset = 0;
}

void bfree()
{
    free(bucket.buckets);
    bucket.buckets = NULL;
    bucket.boffset = 0;
}

void bafree()
{
    for (int i = 0; i < HEAP_BUCKETS; ++i)
        {
            if (bucket.buckets[i].heap != NULL) hfree(&bucket.buckets[i]);
        }
    bfree();
    bucket.boffset = 0;
}


// ================================
// ================================
// ================================

void debugp(char *s)
{
    printf("DEBUG [%s]\n", s);
}

bool is_in(char *string, char c, int string_length)
{
    for (int i = 0; i < string_length; ++i)
        {
            if (string[i] == c)
                {
                    return true;
                }
        }
    
    return false;
}

bool only_numbers(char *string, int string_length)
{
    // forgot why i even put this here...
    // i should comment wayyyy more often
    if (string[string_length - 1] == '.') return false;
    
    // this wont stop floats because '.' isnt included in ALPHA
    for (int i = 0; i < string_length; ++i)
        {
            if (is_in(ALPHA, string[i], strlen(ALPHA)))
                {
                    return false;
                }
        }
    
    return true;
}

enum _DATATYPE_ is_int_float(char *string)
{
    int sln = strlen(string);    
    bool possible_float = false;
    for (int i = 0; i < sln; ++i)
        {
            if (is_in(ALPHA, string[i], strlen(ALPHA)))
                {
                    return _STRING_;
                }
            
            if (string[i] == '.') possible_float = true;
        }
        
    if (possible_float) return _FLOAT_;
    else return _INT_;
}

enum _DATATYPE_ type(char *s)
{
    return is_int_float(s);
}

int cast_to_int(char *string, int stop_id)
{
    int num = 0;
    int sln = strlen(string);
    for (int i = 0; i < sln - stop_id; ++i)
        {
            // 506
            /*
            6 * (10^1) = 6
            0 * (10^2) = 0 -- 106 --> 1 * (10^2) --> 106
            */
            int pos = (int)round(pow(10, i));
            int zero_tracker = 0;
            switch (string[sln - i - 1])
                {
                    case '0':
                        num += 1 * pos;
                        zero_tracker += 1 * pos;
                        break;
                    case '1':
                        num += (1 * pos) - zero_tracker;
                        break;
                    case '2':
                        num += (2 * pos) - zero_tracker;
                        break;
                    case '3':
                        num += (3 * pos) - zero_tracker;
                        break;
                    case '4':
                        num += (4 * pos) - zero_tracker;
                        break;
                    case '5':
                        num += (5 * pos) - zero_tracker;
                        break;
                    case '6':
                        num += (6 * pos) - zero_tracker;
                        break;
                    case '7':
                        num += (7 * pos) - zero_tracker;
                        break;
                    case '8':
                        num += (8 * pos) - zero_tracker;
                        break;
                    case '9':
                        num += (9 * pos) - zero_tracker;
                        break;
                    default:
                        perror("Value is not a number");
                        exit(EXIT_FAILURE);
                        return num;                           
                }
        }
        
    return num;
}
int special_cast_to_int(char *string, int stop_id)
{
    int num = 0;
    int sln = strlen(string);
    for (int i = stop_id; i < sln; ++i)
        {
            // 506
            /*
            6 * (10^1) = 6
            0 * (10^2) = 0 -- 106 --> 1 * (10^2) --> 106
            */
            int pos = (int)round(pow(10, i));
            int zero_tracker = 0;
            switch (string[sln - i - 1])
                {
                    case '0':
                        num += 1 * pos;
                        zero_tracker += 1 * pos;
                        break;
                    case '1':
                        num += (1 * pos) - zero_tracker;
                        break;
                    case '2':
                        num += (2 * pos) - zero_tracker;
                        break;
                    case '3':
                        num += (3 * pos) - zero_tracker;
                        break;
                    case '4':
                        num += (4 * pos) - zero_tracker;
                        break;
                    case '5':
                        num += (5 * pos) - zero_tracker;
                        break;
                    case '6':
                        num += (6 * pos) - zero_tracker;
                        break;
                    case '7':
                        num += (7 * pos) - zero_tracker;
                        break;
                    case '8':
                        num += (8 * pos) - zero_tracker;
                        break;
                    case '9':
                        num += (9 * pos) - zero_tracker;
                        break;
                    default:
                        perror("Value is not a number");
                        exit(EXIT_FAILURE);
                        return num;                           
                }
        }
        
    return num;
}

float cast_to_float(char *string)
{
    char dot_id = 0;
    for (int i = 0; i < strlen(string); ++i)
        {
            if (string[i] == '.')
                {
                    dot_id = i + 1;
                    break;
                }
        }
    
    int ten_power = 10;
    int num = cast_to_int(string, dot_id);
    if (num > 9 && num < 100) ten_power = 100;
    else if (num > 99 && num < 1000) ten_power = 1000;
    else if (num > 999 & num < 10000) ten_power = 10000;
    float _num = (float)num / (float)ten_power;
    float __num = (float)special_cast_to_int(string, dot_id + 1);
    
    return __num + _num;
}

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

Casted convert(char *string, enum _DATATYPE_ type)
{
    Casted cast;
    cast.type = type;
    switch (type)
        {
            case _INT_:
                cast.data.inum = cast_to_int(string, 0);
                return cast;
            case _FLOAT_:
                cast.data.fnum = cast_to_float(string);
                return cast;
            case _STRING_:
                cast.data.string = string;
                return cast;
        }
}

// int to string
char *its(int num)
{
    char *string = alloc(16);
    snprintf(string, 16, "%d", num);
    
    return string;
}