#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "coms/common.h"

void raise_err(char *code)
{
    printf("Error: %s\n", code);
}

// raise unexpected token error
void raise_uterr()
{
    raise_err("Unexpected token");
}

int line_of(int *token_num, LineMapping *line_info)
{
    int line = 0;
    int tracker = 0;

    // printf("token cnt: %d\n", line_info->token_cnt[0]);
    // printf("matching token: %d\n", *token_num);

    while (tracker < *token_num)
        {
            // printf("%d\n", line_info->token_cnt[line]);
            tracker += line_info->token_cnt[line];
            line++;
        }

    return line;
}

void cinto_surr(char *copy_from, char *copy_into, char surr_with)
{
    int len = strlen(copy_from) + 1;
    copy_into[0] = surr_with;
    for (int i = 1; i < len; ++i)
        {
            copy_into[i] = copy_from[i - 1];
        }
    copy_into[len] = '\'';
}    

void raise(char **errs, int argln)
{
    printf("\n\033[33mError\033[0m");
    printf("\n--> ");
    for (int i = 0; i < argln; ++i) printf("%s", errs[i]);
    printf("\n\n");

    exit(1);
}
