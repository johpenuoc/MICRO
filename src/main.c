#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <sys/stat.h>

#include "coms/common.h"
#include "src/syntax/scan.h"
#include "src/syntax/parser.h"
#include "src/syntax/compiler.h"
#include "src/vm/driver.h"

// this is the global variable for memory
//Bucket bucket;
// ======================================

void printn(NodeMaster *stack, int *depth, char *s)
{
    for (int j = 0; j < *depth; ++j) printf("\t");
    if (stack->utype == NODE)
        {
            printf("\033[34mNODE:\033[0m \033[32m[%s]\033[0m", type_names[stack->UNION.Node.type]);
            int tn_len = 14 - strlen(type_names[stack->UNION.Node.type]);
            for (int h = 0; h < tn_len - 1; ++h) printf("-");
            printf(">");
            
            printf("[");
            printf("\033[34m%s\033[0m", stack->UNION.Node.stor);
            printf("]\n");
            //printf("[%s]", stack->UNION.Node.stor);
        }
    else
        {
            printf("\033[31mSTACK: \033[0m");
            printf("\033[31m[\033[0m");
            printf("%s", type_names[stack->UNION.Nodes.type]);//, stack->UNION.Nodes.nodeln);
            printf("\033[31m]\033[0m\n");
            (*depth)++;
            //printf("[");
            for (int i = 0; i < stack->UNION.Nodes.nodeln; ++i)
                {
                    NodeMaster node_s = stack->UNION.Nodes.nodes[i];
                    printn(&node_s, depth, s);
                    //if (i + 1 < stack->UNION.Nodes.nodeln) printf(" ");
                }
            //printf("]");
            (*depth)--;
        }
}


int main(int argc, char **argv)
{
    if (argc < 2)
        {
            printf("No file to execute.\n");
            return 1;
        }
    
    FILE *file = fopen(argv[1], "rb");
    
    if (file == NULL)
        {
            printf("Unable to open file '%s'\n", argv[1]);
            return 1;
        }
        
    // we find the size of the file so that
    // we can reserve enough memory to at least
    // read it (its the minimum amount of memory
    // to compile, not the total amount needed to
    // also run it)
    //struct stat file_status;
    //long int fsize = file_status.st_size;
    // we reserve memory at the beginning of the program
    long int fsize;
    fseek(file, 0, SEEK_END);
    fsize = ftell(file);
    reserve(&fsize);
    rewind(file);
          
    // ============COMPILER STAGES============
    
    List token_list = tokenize2(file);
    Token *token = (Token *)(token_list.element);
    LineMapping *line_info = token_list.im_really_hungry_i_want_lasagne;
    fclose(file);
    
    printf("\t\t>>>> %d\n", token_list.length);
    for (int i = 0; i < token_list.length - 1; ++i)
        {
            printf("[%s] \t %s\n", type_names[token[i].type], token[i].stor);
        }
    
    NodeMaster _stack = stack(&token_list, line_info);
    
    // this is just for printing
    int depth;
    depth = 0;
    char *s;
    printn(&_stack, &depth, s);
    
    void *bs_bsi = compile(&_stack);
    
    // now we actually run the code!
    pipeline(bs_bsi);
    
    // =======================================
    
    // this just prints out the tokens after 'tokenize(file);, line 91'
    /*for (int i = 0; i < token_list.length - 1; ++i)
        {
            printf("[%s] \t %s\n", type_names[token[i].type], token[i].stor);
        }*/
    
    return 0;
}
