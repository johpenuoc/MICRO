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

    printf("line: %d\n", line);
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

void raise(LineMapping *lm, int line_num, char **errs, int argln, int precise, Token *tokens)
{
    printf("\n\033[33mError\033[0m");
    printf("\n--> ");
    for (int i = 0; i < argln; ++i) printf("%s", errs[i]);

    if (precise)
        {
            // precise -= 1;
            printf(":\n\n");

            
            printf("%5d|  ", line_num);

            for (int i = 0; i < 4; ++i) printf(" ");

            int total_tokens_across_lines = 0;
            for (int i = 0; i < line_num - 1; ++i) total_tokens_across_lines += lm->token_cnt[i];
            int token_amnt = lm->token_cnt[line_num - 1];
            // printf("%d\n", token_amnt);
            int char_cnt = 0;
            for (int i = 0; i < token_amnt; ++i)
                {
                    Token token = tokens[total_tokens_across_lines + i];

                    char_cnt += token.len + 1;
                    if (total_tokens_across_lines + i == precise)
                        {
                            printf("\033[31m%s\033[0m ", token.stor);
                        }
                    else printf("%s ", token.stor);
                }

            printf("\n");
            // for (int i = 0; i < 6; ++i) printf("  ");

            // for (int i = 0; i < token_amnt; ++i)
                // {
                    // if (token_amnt + i == precise)
                        // {
                            // printf("^");
                            // break;
                        // }
    
                    // printf("  ");
               // }
            // printf("\n");
            for (int i = 0; i < 12; ++i) printf("-");
            for (int i = 0; i < token_amnt; ++i)
                {
                    if (total_tokens_across_lines + i == precise)
                        {
                            printf("^");
                            break;
                        }
    
                    printf("--");
               }
        }
    printf("\n\n");

    exit(1);
}
