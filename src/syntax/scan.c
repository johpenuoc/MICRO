#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#include "coms/common.h"

static void append_lm(LineMapping *lm, int line_num, int token_cnt, int lm_index)
{
    if (lm_index >= lm->size)
        {
            lm->size *= 2;
            lm->line_nums = ralloc(lm->line_nums, sizeof(int) * lm->size);
            lm->token_cnt = ralloc(lm->token_cnt, sizeof(int) * lm->size);
        }

    lm->line_nums[lm_index] = line_num;
    lm->token_cnt[lm_index] = token_cnt;
}


List preprocessor(FILE *file)
{
    int char_max = 3;
    char *buf = alloc(char_max);
    int cnt = 0;
    
    bool in_mode = false;
    char mode_type;

    int line_cnt = 0;
    int token_cnt = 0;
    int lm_index = 0;
    LineMapping *lm = alloc(sizeof(LineMapping));
    lm->size = 20;
    lm->line_nums = alloc(sizeof(int) * lm->size);
    lm->token_cnt = alloc(sizeof(int) * lm->size);
    
    char c;
    char prev;
    while ((c = fgetc(file)) != EOF)
        {

            if (cnt >= char_max - 1)
                {
                    char_max += 3;
                    char *checker = ralloc(buf, char_max);
                    
                    if (checker == NULL)
                        {
                            break;
                        }
                    buf = checker;
                }
            if(c == '\n') { append_lm(lm, line_cnt, token_cnt, lm_index); line_cnt++; token_cnt = 0; lm_index++; continue; }
                
            if (c == '\t') continue;
            
            if (!in_mode)
                {   
                    if (is_in(MODE, c, 2))
                        {
                            in_mode = true;
                            mode_type = c;
                            
                            buf[cnt] = ' ';
                            token_cnt++;
                            cnt++;

                            // append_lm(lm, line_cnt, cnt, lm_index);
                        }
                    
                    bool is_term = is_in(TERM, c, 20);
                    if (!in_mode && is_term)
                        {   
                            buf[cnt] = ' ';
                            token_cnt++;
                            cnt++;

                            // append_lm(lm, line_cnt, cnt, lm_index);
                        }
                        
                    

                        buf[cnt] = c;
                        cnt++;
                        // append_lm(lm, line_cnt, cnt, lm_index);

                        if (is_term)
                            {
                                buf[cnt] = ' ';
                                token_cnt++;
                                cnt++;

                                // append_lm(lm, line_cnt, cnt, lm_index);
                            }
                }
            else
                {              
                    buf[cnt] = c;
                    cnt++;   
                    // append_lm(lm, line_cnt, cnt, lm_index);
                    
                    if (c == mode_type && !(buf[cnt - 2] == '\\'))
                        {
                            in_mode = false;
                            buf[cnt] = ' ';
                            token_cnt++;
                            cnt++;

                            // append_lm(lm, line_cnt, cnt, lm_index);
                        }
                }

            prev = c;
        }

    // printf("Lines: %d\n", line_cnt);
    // printf("Tokens: %d\n", cnt);
        
    return (List){ .element = buf, .length = cnt, .im_really_hungry_i_want_lasagne = lm };
}

char *incr(char *curr, int *len, char indv)
{
    curr[(*len) - 1] = indv;
    (*len)++;
    curr = ralloc(curr, *len);
    
    return curr;
}

void shift_down(Token *tokens, int start, int jump, int tokens_length)
{
    // not sure why it has to be 'start - 1'
    // not gonna bother knowing, just let it be
    for (int i = start - 1; i < tokens_length - jump; ++i)
        {
            tokens[i] = tokens[i + jump];
        }
    
    tokens = ralloc(tokens, sizeof(Token) * tokens_length - jump);
}

void is_float(Token *tokens, int *token_cnt)
{
    int token_cnt_change;
    char *number;
    int incr = 0;
    for (int i = 1; i < (*token_cnt) - 2; ++i)
        {
            enum _TYPE_ currt = tokens[i].type;
            enum _TYPE_ prevt = tokens[i - 1].type;
            enum _TYPE_ nextt = tokens[i + 1].type;
            
            if (prevt == NUMBER && currt == DECIMAL && nextt == NUMBER)
                {
                    float num1 = atof(tokens[i - 1].stor);
                    float num2 = atof(tokens[i + 1].stor) / powf(10.0f, strlen(tokens[i + 1].stor));
                    float res = num1 + num2;

                    char **tstor = &(tokens[i - 1].stor);

                    // printf("float before: %s\n", *tstor);
                    char **tstor2 = &(tokens[i + 1].stor);
                    int len1 = strlen(*tstor);
                    int len2 = 1;
                    int len3 = strlen(*tstor2);

                    size_t size = len1 + len2 + len3 + 1;
                    *tstor = ralloc(*tstor, len1 + len2 + len3 + 1);
                    snprintf(*tstor, size, "%f", res);                       
                    // *(*tstor + 1) = '.';
                    // for (int i = 0; i < len3; ++i) memcpy(*tstor + 2 + i, *tstor2 + i, 1);
                    // *(*tstor + len1 + 1 + len3 + 1) = '\0';
                    // printf("FLOATTTT: %s\n", *tstor);
                    /*number = alloc(len);
                
                    for (int j = 0; j < len; ++j) number[j] = (*tstor)[j];
                    
                    len++;
                    number = alloc(len);
                    number[len - 1] = '.';
                    
                    char **tstor2 = &(tokens[i + 1].stor);
                    int str2_len = strlen(*tstor2);
                    number = ralloc(number, (len + str2_len));
                    
                    for (int j = 0; j < str2_len; ++j) number[len + j] = *tstor2[j];
                    len += str2_len;
                    number[len] = '\0';
                    
                    *tstor = ralloc(*tstor, len);
                    strcpy(*tstor, number);*/
                    shift_down(tokens, i + 1, 2, (*token_cnt));
                    (*token_cnt) -= 2;
                    
                    //printf("FLOAT NUMBER IN SCAN is_float: %s\n", number);
                    
                    //free(number);
                    
                }  
        }
}

void combine_tokens(Token *tokens, int *token_cnt, enum _TYPE_ T1, enum _TYPE_ T2, enum _TYPE_ MT)
{
    int token_cnt_change;
    char *number;
    int incr = 0;
    for (int i = 1; i < (*token_cnt) - 1; ++i)
        {
            enum _TYPE_ currt = tokens[i].type;
            enum _TYPE_ prevt = tokens[i - 1].type;
            
            if (prevt == T1 && currt == T2)
                {
                    char **tstor = &(tokens[i - 1].stor);
                    int len = strlen(*tstor);
                    number = alloc(len);
                
                    for (int j = 0; j < len; ++j) number[j] = (*tstor)[j];
                    
                    //len++;
                    
                    char **tstor2 = &(tokens[i].stor);
                    int str2_len = strlen(*tstor2);
                    number = ralloc(number, (len + str2_len));
                    
                    for (int j = 0; j < str2_len; ++j) number[len + j] = (*tstor2)[j];
                    len += str2_len;
                    number[len] = '\0';
                    
                    *tstor = ralloc(*tstor, len);
                    strcpy(*tstor, number);
                    shift_down(tokens, i + 1, 1, (*token_cnt));
                    (*token_cnt) -= 1;
                    
                    tokens[i - 1].type = MT;
                    
                    //free(number);
                    
                }  
        }
}

List tokenize(FILE *file)
{
    List l = preprocessor(file);
    
    Token *tokens = alloc(sizeof(Token));
    int token_cnt = 1;
    
    char *curr = alloc(1);
    int len = 1;
    int *len_ptr = &len;
    
    bool in_mode = false;
    char mode_type;
    
    char *indv = (char *)l.element;
    for (int i = 0; i < l.length; ++i)
        {   
            if (!in_mode && (indv[i] == '"' || indv[i] == '#'))
                {
                    in_mode = true;
                    mode_type = indv[i];
                    
                    curr = curr = incr(curr, len_ptr, indv[i]);
                }
            else if (in_mode && indv[i] == mode_type && indv[i - 1] != '\\')
                {
                    in_mode = false;
                    curr = incr(curr, len_ptr, indv[i]);
                }
            
            //                                                           this condition seems to have fixed it??
            else if (!in_mode && indv[i] == ' ' && indv[i - 1] != ' ' && i > 0)
                {    
                    curr[(*len_ptr) - 1] = '\0';  
                    tokens[token_cnt - 1].stor = curr;
                    tokens[token_cnt - 1].len = (*len_ptr) - 1;
                    
                    if (strcmp(curr, "(") == 0) tokens[token_cnt - 1].type = LPAREN;
                    else if (strcmp(curr, ")") == 0) tokens[token_cnt - 1].type = RPAREN;
                    else if (strcmp(curr, "{") == 0) tokens[token_cnt - 1].type = LBRACE;
                    else if (strcmp(curr, "}") == 0) tokens[token_cnt - 1].type = RBRACE;
                    else if (strcmp(curr, "[") == 0) tokens[token_cnt - 1].type = LBRACKET;
                    else if (strcmp(curr, "]") == 0) tokens[token_cnt - 1].type = RBRACKET;
                    else if (strcmp(curr, ",") == 0) tokens[token_cnt - 1].type = COMMA;
                    else if (strcmp(curr, ".") == 0) tokens[token_cnt - 1].type = DECIMAL;
                    else if (strcmp(curr, ":") == 0) tokens[token_cnt - 1].type = COLON;
                    else if (strcmp(curr, ";") == 0) tokens[token_cnt - 1].type = SCOLON;
                    else if (strcmp(curr, "+") == 0) tokens[token_cnt - 1].type = ADD;
                    else if (strcmp(curr, "-") == 0) tokens[token_cnt - 1].type = SUB;
                    else if (strcmp(curr, "*") == 0) tokens[token_cnt - 1].type = STAR;
                    else if (strcmp(curr, "/") == 0) tokens[token_cnt - 1].type = DIV;
                    else if (strcmp(curr, "=") == 0) tokens[token_cnt - 1].type = EQUAL;
                    else if (strcmp(curr, "^") == 0) tokens[token_cnt - 1].type = POWER;
                    else if (strcmp(curr, ">") == 0) tokens[token_cnt - 1].type = GTHAN;
                    else if (strcmp(curr, "<") == 0) tokens[token_cnt - 1].type = LTHAN;
                    else if (strcmp(curr, "@") == 0) tokens[token_cnt - 1].type = METADATA;
                    
                    else if (strcmp(curr, "==") == 0) tokens[token_cnt - 1].type = EQUIVALENT;
                    else if (strcmp(curr, ">=") == 0) tokens[token_cnt - 1].type = GTHAN_OR_EQUAL_TO;
                    else if (strcmp(curr, "<=") == 0) tokens[token_cnt - 1].type = LTHAN_OR_EQUAL_TO;
                    else if (strcmp(curr, "!=") == 0) tokens[token_cnt - 1].type = NOT_EQUAL_TO;
                    else if (strcmp(curr, ":=") == 0) tokens[token_cnt - 1].type = CLASS;
                    
                    else
                        {
                            if (only_numbers(curr, (*len_ptr) - 1)) tokens[token_cnt - 1].type = NUMBER;
                            else if (curr[0] == '#' && curr[(*len_ptr) - 2] == '#') tokens[token_cnt - 1].type = COMMENT;
                            else if (curr[0] == '"' && curr[(*len_ptr) - 2] == '"') tokens[token_cnt - 1].type = STRING;
                            else
                                {
                                    if (strcmp(curr, "&") == 0) tokens[token_cnt - 1].type = AND;
                                    else if (strcmp(curr, "|") == 0) tokens[token_cnt - 1].type = OR;
                                    else if (strcmp(curr, "!") == 0) tokens[token_cnt - 1].type = NOT;
                                    else if (strcmp(curr, "goto") == 0) tokens[token_cnt - 1].type = GOTO;
                                    else if (strcmp(curr, "while") == 0) tokens[token_cnt - 1].type = WHILE;
                                    else if (strcmp(curr, "if") == 0) tokens[token_cnt - 1].type = IF;
                                    else if (strcmp(curr, "else") == 0) tokens[token_cnt - 1].type = ELSE;
                                    else if (strcmp(curr, "fn") == 0) tokens[token_cnt - 1].type = DEF_FN;
                                    else if (strcmp(curr, "ret") == 0) tokens[token_cnt - 1].type = RETURN;
                                    else if (strcmp(curr, "cls") == 0) tokens[token_cnt - 1].type = DEF_CLS;
                                    else if (strcmp(curr, "_init") == 0) tokens[token_cnt - 1].type = INIT;
                                    else if (strcmp(curr, "package") == 0) tokens[token_cnt - 1].type = PACKAGE;
                                    else
                                        {
                                            tokens[token_cnt - 1].type = IDENTIFIER;
                                        }
                                }
                        }
                        
                    curr = alloc(1);
                    *len_ptr = 1;
                    
                    token_cnt++;
                    tokens = ralloc(tokens, sizeof(Token) * token_cnt);
                }
            else
                {
                    if ((indv[i] != ' ' && !in_mode) || in_mode) 
                        {
                            curr = incr(curr, len_ptr, indv[i]);
                        }
                }
        }
        
    //free(curr);
    //free(l.element);
    
    // after tokenizing, there are still some things to clear up
    // we firstly need to combine 'DECIMAL's with 'NUMBER's. 
    // this will be a simple gathering.
    
    // a decimal cannot start with a '.', for example:
    // .396 is not allowed. currently, you must type
    // '0.396'
    
    // combine decimals and numbers to create floats
    int *token_cnt_ptr = &token_cnt;
    is_float(tokens, token_cnt_ptr);
    
    
    // combine symbols like '!' and '=' to create multi-char tokens
    // like NOT_EQUAL_TO
    combine_tokens(tokens, token_cnt_ptr, NOT, EQUAL, NOT_EQUAL_TO);
    // i forgot i had this...
    combine_tokens(tokens, token_cnt_ptr, EQUAL, EQUAL, EQUIVALENT);
    
    combine_tokens(tokens, token_cnt_ptr, GTHAN, EQUAL, GTHAN_OR_EQUAL_TO);
    combine_tokens(tokens, token_cnt_ptr, LTHAN, EQUAL, LTHAN_OR_EQUAL_TO);
    
    combine_tokens(tokens, token_cnt_ptr, ADD, EQUAL, ADD_EQ);
    combine_tokens(tokens, token_cnt_ptr, SUB, EQUAL, SUB_EQ);
    combine_tokens(tokens, token_cnt_ptr, DIV, EQUAL, DIV_EQ);
    combine_tokens(tokens, token_cnt_ptr, STAR, EQUAL, STAR_EQ);
    
    combine_tokens(tokens, token_cnt_ptr, COLON, COLON, INHERIT);
    
    combine_tokens(tokens, token_cnt_ptr, COLON, EQUAL, CLASS);

    
        
    
    return (List){ .element = tokens, .length = token_cnt, .im_really_hungry_i_want_lasagne = l.im_really_hungry_i_want_lasagne };
}
