#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "parser.h"
#include "src/err/rerr.h"
#include "coms/common.h"

#define MEM_INIT_SIZE 100;

#define MSTACK_INIT_SIZE 10
#define NODEMASTER_SIZE sizeof(NodeMaster)
#define MSTACK_SIZE (MSTACK_INIT_SIZE * NODEMASTER_SIZE)

// ==================NOTICE==================
// i dont usually use comments, but i am here 
// because its a little more complicated,
// especially given that im not used to C
// ==========================================

LineMapping *line_info;


static void unexpected_after_token(Token *_tokens, int token_cnt);
static void expected_this_instead(int token_num, char *expected, Token *tokens);
static void general_err(char *errm);

NodeMaster parse_return(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz);
NodeMaster parse_list_acc(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz);
NodeMaster parse_list(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz);
NodeMaster parse_until(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz);
NodeMaster parse_IDlinker(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz);
NodeMaster parse_scope(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz);
NodeMaster parse_meta_scope(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz);
NodeMaster parse_metadata(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz);
NodeMaster parse_class_init(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz);

// save to mstack
static inline void sto_mstack(NodeMaster *mstack, size_t *mstacksz, NodeMaster *node_s)
{
    int *nodeln = &mstack->UNION.Nodes.nodeln;
    NodeMaster **nodes = &mstack->UNION.Nodes.nodes;
    
    if (*nodeln >= *mstacksz / NODEMASTER_SIZE)
        {
            *mstacksz *= 2;
            *nodes = ralloc(*nodes, *mstacksz);
        }
    (*nodes)[*nodeln] = *node_s;
    (*nodeln)++;
}

static inline void _strcpy(NodeMaster *node, char *stor)
{
    int strln = strlen(stor) + 1;
    node->UNION.Node.stor = alloc(strln);
    strcpy(node->UNION.Node.stor, stor);
}

static inline void umem(NodeMaster *mem, NodeMaster *node_s, size_t *memsz)
{    
    int *nodeln = &mem->UNION.Nodes.nodeln;
    NodeMaster **nodes = &mem->UNION.Nodes.nodes;
    
    if (*nodeln >= *memsz / NODEMASTER_SIZE)
        {
            *memsz *= 2;
            *nodes = ralloc(*nodes, *memsz);
        }
        
    (*nodes)[*nodeln] = *node_s;
    (*nodeln)++;
}

void amem(NodeMaster *mem, size_t *memsz, Token *tokens, int *token_cnt)
{
    Token token = tokens[*token_cnt];
    
    NodeMaster tnode;
    tnode.utype = NODE;
    _strcpy(&tnode, token.stor);
    tnode.UNION.Node.type = token.type;
    
    umem(mem, &tnode, memsz);
}

NodeMaster parse_expr(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    Token token = tokens[*token_cnt];
    // mstack --> ministack, like a branch in a tree 
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = EXPRESSION;
    
    while (true)
        {
            if (token.type == RPAREN || token.type == SCOLON || token.type == COMMA || token.type == LBRACE || token.type == RBRACKET)// || token.type == AND || token.type == OR) 
                {                   
                    NodeMaster mmstack = mem->UNION.Nodes.nodes[mem->UNION.Nodes.nodeln - 1];
                    sto_mstack(&mstack, &mstacksz, &mmstack);
                    
                    (*token_cnt)++;
                    return mstack; 
                }
            else if (token.type == LPAREN)
                {
                    (*token_cnt)++;
                    
                    NodeMaster tmp = parse_expr(tokens, token_cnt, mem, memsz);
                    umem(mem, &tmp, memsz);
                    
                    (*token_cnt)--;
                }
            else if (token.type == DECIMAL)
                {
                    // parse_IDlinker expects to start on the DECIMAL
                    if (tokens[*token_cnt - 1].type != IDENTIFIER)
                        {
                            char *expected = "IDENTIFIER before '.'";
                            debugp("sadfgasdf");
                            expected_this_instead(*token_cnt, expected, tokens);
                        }
                    NodeMaster idlk = parse_IDlinker(tokens, token_cnt, mem, memsz);
                    umem(mem, &idlk, memsz);
                    
                    // parse_expr (the function we're in) expects to go through every token.
                    // parse_IDlinker puts us one ahead. hence '--'
                    (*token_cnt)--;
                }
            else if (token.type == IDENTIFIER && tokens[(*token_cnt) + 1].type == LPAREN)
                {
                    // in other words, this checks whether its a function or not
                    NodeMaster func = parse_func(tokens, token_cnt, mem, memsz);
                    umem(mem, &func, memsz);
                    
                    (*token_cnt)--;
                }
            else if (token.type == IDENTIFIER && tokens[(*token_cnt) + 1].type == LBRACKET)
                {
                    // basically, we're accessing an element in a list
                    NodeMaster list_acc = parse_list_acc(tokens, token_cnt, mem, memsz);
                    umem(mem, &list_acc, memsz);
                    (*token_cnt)--;
                }
            else if (token.type == LBRACKET && tokens[(*token_cnt) - 1].type != IDENTIFIER)
                {
                    // basically, we're in a list
                    debugp("must be here");
                    (*token_cnt)++;
                    NodeMaster list = parse_list(tokens, token_cnt, mem, memsz);
                    
                    umem(mem, &list, memsz);
                    
                    (*token_cnt)--;
                }
            else if (token.type == LBRACKET && tokens[(*token_cnt) - 1].type == IDENTIFIER)
                {
                    (*token_cnt)--;
                    NodeMaster list = parse_list_acc(tokens, token_cnt, mem, memsz);
                    
                    umem(mem, &list, memsz);
                    
                    (*token_cnt)--;
                }
            else if (token.type == NOT)
                {

                    debugp("LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL");
                    // this is a mini-mini stack --> [OP][x][y]                
                    size_t mmstacksz = MSTACK_SIZE;
                    NodeMaster mmstack;
                    mmstack.utype = NODES;
                    mmstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
                    mmstack.UNION.Nodes.nodeln = 0;
                    mmstack.UNION.Nodes.type = NOT;
                    
                    // THE NEXT TOKEN MUST BE LPAREN
                    // [NOT] is syntactically like a 
                    // function. It must be used as:
                    // if !(condition) {} 
                    // it will only invert what is 
                    // within [LPAREN] [expr] [RPAREN]

                    if (tokens[*token_cnt + 1].type != LPAREN)
                        {
                            char *expected = "(";
                            debugp("asjkdfhajkshdf");
                            printf("%d\n", *token_cnt + 1);
                            expected_this_instead(*token_cnt + 1, expected, tokens);
                        }
                    
                    (*token_cnt) += 2;
                    
                    NodeMaster _tmp = parse_expr(tokens, token_cnt, mem, memsz);
                    sto_mstack(&mmstack, &mmstacksz, &_tmp);
                    
                    umem(mem, &mmstack, memsz);
                    
                    (*token_cnt)--;
                    
                }
            else if (token.type == ADD || token.type == SUB || token.type == STAR || token.type == DIV || token.type == NOT_EQUAL_TO || token.type == AND || token.type == OR || token.type == EQUIVALENT || token.type == GTHAN_OR_EQUAL_TO || token.type == LTHAN_OR_EQUAL_TO || token.type == GTHAN || token.type == LTHAN)
                {
                    // this is a mini-mini stack --> [OP][x][y]                
                    size_t mmstacksz = MSTACK_SIZE;
                    NodeMaster mmstack;
                    mmstack.utype = NODES;
                    mmstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
                    mmstack.UNION.Nodes.nodeln = 0;
                    mmstack.UNION.Nodes.type = OPERATION;
                    
                    // fetch the previous token from memory
                    NodeMaster prev_token = mem->UNION.Nodes.nodes[mem->UNION.Nodes.nodeln - 1];
                    
                    // assign the first value (the terminal index) to the assignment token [ ADD || SUB || STAR || DIV || AND || OR ]      
                    NodeMaster term;
                    term.utype = NODE;
                    term.UNION.Node.type = token.type;
                    _strcpy(&term, token.stor);
                    
                    // copy it into mini-mini stack
                    sto_mstack(&mmstack, &mmstacksz, &term);
                    
                    // copy the next two values into the mini stack
                    //     left token (which is in mem) 
                    sto_mstack(&mmstack, &mmstacksz, &prev_token);
                    
                    //    right token
                    NodeMaster next_token;
                    if (tokens[(*token_cnt) + 1].type == LPAREN)
                        {
                            (*token_cnt) += 2;
                            next_token = parse_expr(tokens, token_cnt, mem, memsz);
                            (*token_cnt)--;
                        }
                    else if (tokens[(*token_cnt) + 1].type == IDENTIFIER && tokens[(*token_cnt) + 2].type == DECIMAL)
                        {
                            (*token_cnt)++;
                            amem(mem, memsz, tokens, token_cnt);
                            
                            (*token_cnt)++;
                            next_token = parse_IDlinker(tokens, token_cnt, mem, memsz);
                            (*token_cnt)--;
                        }
                    else if (tokens[(*token_cnt) + 1].type == IDENTIFIER && tokens[(*token_cnt) + 2].type == LPAREN)
                        {
                            (*token_cnt)++;
                            // in other words, this checks whether its a function or not
                            NodeMaster func = parse_func(tokens, token_cnt, mem, memsz);
                            umem(mem, &func, memsz);
                            
                            (*token_cnt)--;
                        }
                    else if (tokens[(*token_cnt) + 1].type == IDENTIFIER && tokens[(*token_cnt) + 2].type == LBRACKET)
                        {
                            (*token_cnt)++;
                            next_token = parse_list_acc(tokens, token_cnt, mem, memsz);
                            umem(mem, &next_token, memsz);
                            
                            (*token_cnt)--;
                        }
                    else if (tokens[(*token_cnt) + 1].type == NOT)
                        {
                            
                            size_t _mmstacksz = MSTACK_SIZE;
                            NodeMaster _mmstack;
                            _mmstack.utype = NODES;
                            _mmstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
                            _mmstack.UNION.Nodes.nodeln = 0;
                            _mmstack.UNION.Nodes.type = NOT;
                                                
                            (*token_cnt) += 3;
                    
                            NodeMaster _tmp = parse_expr(tokens, token_cnt, mem, memsz);
                            sto_mstack(&_mmstack, &_mmstacksz, &_tmp);

                            umem(mem, &_mmstack, memsz);
                            debugp("sakjdfhlakjshdflakjsdhflakjsdhflasdf");

                            next_token = _mmstack;

                            (*token_cnt)--;
                        }
                    else
                        {
                            next_token.utype = NODE;
                            next_token.UNION.Node.type = tokens[(*token_cnt) + 1].type;
                            _strcpy(&next_token, tokens[(*token_cnt) + 1].stor);
                            
                            (*token_cnt)++;
                        }
                    
                    sto_mstack(&mmstack, &mmstacksz, &next_token);
                    
                    // update the memory
                    umem(mem, &mmstack, memsz);  
                }
            else amem(mem, memsz, tokens, token_cnt);
                
            (*token_cnt)++;
            token = tokens[*token_cnt];
        }
}

NodeMaster _parse_condition(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    size_t condsz = MSTACK_SIZE;
    NodeMaster cond;
    cond.utype = NODES;
    cond.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    cond.UNION.Nodes.nodeln = 0;
    cond.UNION.Nodes.type = CONDITION;
    
    while (true)
        {   
            NodeMaster expr = parse_expr(tokens, token_cnt, mem, memsz);
            
            /*condsz += sizeof(expr);
            cond.UNION.Nodes.nodes = realloc(cond.UNION.Nodes.nodes, condsz);
            cond.UNION.Nodes.nodes = ralloc(cond.UNION.Nodes.nodes, condsz);
            cond.UNION.Nodes.nodes[cond.UNION.Nodes.nodeln] = expr;
            cond.UNION.Nodes.nodeln++;*/
            sto_mstack(&cond, &condsz, &expr);
            
            (*token_cnt)--;
            
            const enum _TYPE_ TT = tokens[*token_cnt].type;
            if (TT == SCOLON || TT == LBRACE)
                {
                    return cond;
                }
        }
}

NodeMaster parse_assignment(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{       
    // =================================================
    // THIS FUNCTION EXPECTS TO BE ON [IDENTIFIER] FIRST
    // =================================================
    
    NodeMaster token = mem->UNION.Nodes.nodes[mem->UNION.Nodes.nodeln - 1];
    Token next_token = tokens[(*token_cnt) + 1];
    
    // mstack --> ministack, like a branch in a tree   
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = ASSIGNMENT;
    
    // assign the first value (the terminal index) to the assignment token [EQUAL]
    NodeMaster assig;
    assig.utype = NODE;
    assig.UNION.Node.type = next_token.type;
    _strcpy(&assig, next_token.stor);
    
    // copy that value into the stack (actually placing it into the stack)
    sto_mstack(&mstack, &mstacksz, &assig);

    // append variable [IDENTIFIER] to be assigned
    sto_mstack(&mstack, &mstacksz, &token);
    
    // find the assignment value  
    *token_cnt += 2;
    NodeMaster value = parse_expr(tokens, token_cnt, mem, memsz);
    
    NodeMaster *valuen = &value.UNION.Nodes.nodes[0];
    if (valuen->utype == NODE)
        {
            NodeMaster new_value;
            new_value.utype = NODE;
            new_value.UNION.Node.type = valuen->UNION.Node.type;
            new_value.UNION.Node.stor = valuen->UNION.Node.stor;
            
            value = new_value;
        }
    
    // append value into the stack   
    sto_mstack(&mstack, &mstacksz, &value);
    
    return mstack;
}

NodeMaster parse_func(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    // this is the function-name token [IDENTIFIER]
    Token token = tokens[*token_cnt];
    
    // mstack --> ministack, like a branch in a tree 
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = FUNCTION_CALL;
      
    // get the function-name identifier
    NodeMaster func_name;
    func_name.utype = NODE;
    func_name.UNION.Node.type = token.type;
    _strcpy(&func_name, token.stor);
    
    // append it into mstack
    sto_mstack(&mstack, &mstacksz, &func_name);
    
    // this is to catch each argument in a function call
    size_t argsz = MSTACK_SIZE;
    NodeMaster args;
    args.utype = NODES;
    args.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    args.UNION.Nodes.nodeln = 0;
    args.UNION.Nodes.type = ARGUMENTS;
    
    *token_cnt += 3;
    bool update = false;
    while (true)
        {       
            token = tokens[*token_cnt];
            
            if (tokens[(*token_cnt) - 1].type == RPAREN) break;
    
            if (!update)
                {
                    amem(mem, memsz, tokens, token_cnt);
                    update = true;
                    (*token_cnt)--;
                }
            NodeMaster arg = parse_expr(tokens, token_cnt, mem, memsz);
            umem(mem, &arg, memsz);
            
            sto_mstack(&args, &argsz, &arg);
        }
    
    /*NodeMaster tmp = parse_expr(tokens, token_cnt, mem, memsz);
    umem(mem, tmp, memsz);*/
    umem(mem, &args, memsz);
    
    // append it into mstack
    sto_mstack(&mstack, &mstacksz, &args);
    
    return mstack;
}

//player.box.x
// [.] [player] [[.] [box] [[.] [x]]]
NodeMaster parse_IDlinker(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    Token token = tokens[*token_cnt];
    
    // mstack --> ministack, like a branch in a tree 
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = ID_LINKER;
    
    while (true)
        { 
            if (token.type == SCOLON || token.type != IDENTIFIER && token.type != DECIMAL) 
                {                   
                    NodeMaster mmstack = mem->UNION.Nodes.nodes[mem->UNION.Nodes.nodeln - 1];
                    sto_mstack(&mstack, &mstacksz, &mmstack);
                    
                    return mstack; 
                }
            else if (token.type == DECIMAL)
                {
                    // this is a mini-mini stack --> [OP][x][y]                
                    size_t mmstacksz = MSTACK_SIZE;
                    NodeMaster mmstack;
                    mmstack.utype = NODES;
                    mmstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
                    mmstack.UNION.Nodes.nodeln = 0;
                    mmstack.UNION.Nodes.type = ID_LINKER;
                    
                    // fetch the previous token from memory
                    NodeMaster prev_token = mem->UNION.Nodes.nodes[mem->UNION.Nodes.nodeln - 1];
                    
                    // assign the first value (the terminal index) to the assignment token [ DECIMAL ]      
                    NodeMaster term;
                    term.utype = NODE;
                    term.UNION.Node.type = token.type;
                    _strcpy(&term, token.stor);
                    
                    // copy it into mini-mini stack
                    sto_mstack(&mmstack, &mmstacksz, &term);
                    
                    // copy the next two values into the mini stack
                    //     left token (which is in mem) 
                    sto_mstack(&mmstack, &mmstacksz, &prev_token);
                    
                    //    right token
                    NodeMaster next_token;
                    if (tokens[(*token_cnt) + 2].type == LPAREN)
                        {
                            (*token_cnt)++;
                            next_token = parse_func(tokens, token_cnt, mem, memsz);
                            
                            (*token_cnt)--;
                        }
                    else if (tokens[(*token_cnt) + 2].type == LBRACKET)
                        {
                            (*token_cnt)++;
                            next_token = parse_list_acc(tokens, token_cnt, mem, memsz);
                            
                            (*token_cnt)--;
                        }
                    else
                        {
                            next_token.utype = NODE;
                            next_token.UNION.Node.type = tokens[(*token_cnt) + 1].type;
                            _strcpy(&next_token, tokens[(*token_cnt) + 1].stor);
                            
                            (*token_cnt)++;
                        };
                    
                    sto_mstack(&mmstack, &mmstacksz, &next_token);
                    
                    // update the memory
                    umem(mem, &mmstack, memsz);
                }
            else amem(mem, memsz, tokens, token_cnt);
                
            (*token_cnt)++;
            token = tokens[*token_cnt];
        }
    
}

NodeMaster parse_if(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    // =================================================
    // THIS FUNCTION EXPECTS TO BE ON [IF] FIRST
    // =================================================
    
    // initialize mstack
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = IF;
    
    // grab first token
    // which should be the [IF] token, btw
    NodeMaster if_token;
    if_token.utype = NODE;
    if_token.UNION.Node.type = tokens[*token_cnt].type;
    _strcpy(&if_token, tokens[*token_cnt].stor);
    
    // append if_token into mstack 
    sto_mstack(&mstack, &mstacksz, &if_token);
    
    // parse the conditional statement
    (*token_cnt)++;
    size_t condssz = 0;
    NodeMaster conds;
    conds.utype = NODES;
    conds.UNION.Nodes.type = CONDITION;
    conds.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    conds.UNION.Nodes.nodeln = 0;
    
    NodeMaster cond = _parse_condition(tokens, token_cnt, mem, memsz);
    
    // append cond into mstack
    sto_mstack(&mstack, &mstacksz, &cond);
    
    // parse scope
    (*token_cnt)++;
    NodeMaster scope = parse_scope(tokens, token_cnt, mem, memsz);
    
    // append scope into mstack
    sto_mstack(&mstack, &mstacksz, &scope);
    
    // =============== ELSE ===============
    // this is an optional token.
    // we will check for an else, then a possible IF afterwards.
    // if IF exists, call a parse_if at that token.
    // if a scope exists after ELSE, call parse_scope
    
    // checking if an ELSE exists at all
    (*token_cnt)++;
    if (!(tokens[*token_cnt].type == ELSE)) 
        {
          (*token_cnt)--;
          return mstack;  
        }
    
    size_t else_tokensz = MSTACK_SIZE;
    NodeMaster else_token;
    else_token.utype = NODES;
    else_token.UNION.Nodes.type = ELSE;
    else_token.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    else_token.UNION.Nodes.nodeln = 0;

    // check whether there is an IF after the ELSE
    (*token_cnt)++;
    if (tokens[*token_cnt].type == IF)
        {
            NodeMaster _if_token = parse_if(tokens, token_cnt, mem, memsz);
            
            sto_mstack(&else_token, &else_tokensz, &_if_token);
        }
    else
        {
            // parse scope
            (*token_cnt)++;
            NodeMaster _scope = parse_scope(tokens, token_cnt, mem, memsz);
            
            // append scope into mstack
            sto_mstack(&else_token, &else_tokensz, &_scope);
        }
    
    sto_mstack(&mstack, &mstacksz, &else_token);
    
    return mstack;
}

NodeMaster parse_metadata(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    // =================================================
    // THIS FUNCTION EXPECTS [METADATA] (@)
    // =================================================

    // mstack --> ministack, like a branch in a tree
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = METADATA;
    
    // grab the metadata type
    (*token_cnt)++;
    NodeMaster meta_type;
    meta_type.utype = NODE;
    meta_type.UNION.Node.type = tokens[*token_cnt].type;
    _strcpy(&meta_type, tokens[*token_cnt].stor);
    sto_mstack(&mstack, &mstacksz, &meta_type);
    
    // grab the meta-scope that it's tagged to
    (*token_cnt) += 2;
    NodeMaster mscope = parse_meta_scope(tokens, token_cnt, mem, memsz);
    sto_mstack(&mstack, &mstacksz, &mscope);
    
    (*token_cnt)++;
    
    return mstack;
}

NodeMaster parse_meta_scope(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    // =================================================
    // THIS FUNCTION EXPECTS TO BE ON THE TOKEN AFTER
    // [LBRACE] (A.K.A., THE FIRST TOKEN IN A SCOPE)
    // =================================================
    
    // mstack --> ministack, like a branch in a tree 
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = META_SCOPE;
    
    Token token = tokens[*token_cnt];
    Token next_token = tokens[(*token_cnt) + 1];
    
    amem(mem, memsz, tokens, token_cnt);
    while (true)
        {   
            // checking if any are terminal
            const enum _TYPE_ TOKEN_TYPE = token.type;
            const enum _TYPE_ NEXT_TOKEN_TYPE = next_token.type;
            // printf("in until: %s\n", type_names[tokens[*token_cnt].type]);            
            switch (TOKEN_TYPE)
            {
                case RBRACE:
                    // if this is un-commented, it will always have TYPE: [RPAREN]
                    // at the end of the mstack.
                    
                    /*NodeMaster mmstack = mem->UNION.Nodes.nodes[mem->UNION.Nodes.nodeln - 1];
                    mstacksz += sizeof(mmstack);
                    mstack.UNION.Nodes.nodes = realloc(mstack.UNION.Nodes.nodes, mstacksz);
                    mstack.UNION.Nodes.nodes[mstack.UNION.Nodes.nodeln] = mmstack;
                    mstack.UNION.Nodes.nodeln++;*/
                    (*token_cnt)++;
                    return mstack;
                case RETURN:
                    {
                        NodeMaster mmstack = parse_return(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);
                        
                        (*token_cnt)--;
                    }
                    break;
                case LBRACKET:
                    {
                        (*token_cnt)--;
                        NodeMaster mmstack = parse_list_acc(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);
                    }
                    break;
                case WHILE:
                    {
                        NodeMaster mmstack = parse_until(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);
                    }
                    break;
                case IDENTIFIER:  
                    if (NEXT_TOKEN_TYPE == LPAREN)
                        {
                            NodeMaster mmstack = parse_func(tokens, token_cnt, mem, memsz);
                            
                            // append it to the stack       
                            sto_mstack(&mstack, &mstacksz, &mmstack);
                            
                        }
                    else if (NEXT_TOKEN_TYPE == LBRACKET)
                        {
                            NodeMaster mmstack = parse_list_acc(tokens, token_cnt, mem, memsz);
                            // (*token_cnt)++;
                            // append it to the stack       
                            // sto_mstack(&mstack, &mstacksz, &mmstack);
                            
                            umem(mem, &mmstack, memsz);
                            break;
                        }
                    // might only need to be (NEXT_TOKEN_TYPE == EQUAL)
                    else if (NEXT_TOKEN_TYPE == EQUAL || NEXT_TOKEN_TYPE == ADD_EQ || NEXT_TOKEN_TYPE == SUB_EQ || NEXT_TOKEN_TYPE == STAR_EQ || NEXT_TOKEN_TYPE == DIV_EQ)
                        {
                            amem(mem, memsz, tokens, token_cnt);
                            NodeMaster mmstack = parse_assignment(tokens, token_cnt, mem, memsz);
                            
                            // append it to the stack       
                            sto_mstack(&mstack, &mstacksz, &mmstack);
                            
                            (*token_cnt)--;
                            break;
                        }
                    else if (NEXT_TOKEN_TYPE == CLASS)
                        {
                            NodeMaster mmstack = parse_class_init(tokens, token_cnt, mem, memsz);
                            
                            umem(mem, &mmstack, memsz);
                            
                            sto_mstack(&mstack, &mstacksz, &mmstack);
                        }
                    else if (NEXT_TOKEN_TYPE == DECIMAL)
                        {
                            NodeMaster mmstack = parse_IDlinker(tokens, token_cnt, mem, memsz);
                        
                            // append it to the stack       
                            
                            (*token_cnt)--;
                            
                            umem(mem, &mmstack, memsz);
                            
                            //token_cnt--;
                            
                            // the final linker may be a function call.
                            // we know if its a function call by whether
                            // there are brackets on the end of it.
                            // if there are, then we call it.
                            if (tokens[*token_cnt].type == RPAREN)
                                {
                                    NodeMaster mmmstack = mem->UNION.Nodes.nodes[mem->UNION.Nodes.nodeln - 1];
                                    sto_mstack(&mstack, &mstacksz, &mmmstack);
                                }
                        }
                    else if (NEXT_TOKEN_TYPE == ADD || NEXT_TOKEN_TYPE == SUB || NEXT_TOKEN_TYPE == STAR || NEXT_TOKEN_TYPE == DIV)
                        {
                            // NodeMaster mmstack = parse_expr(tokens, token_cnt, mem, memsz);
                            
                            // append it to the stack       
                            // sto_mstack(&mstack, &mstacksz, &mmstack);
                            unexpected_after_token(tokens, *token_cnt);
                        }
                    else
                        {
                            unexpected_after_token(tokens, *token_cnt);
                        }
                    break;
                case DEF_FN:
                    {
                        //(*token_cnt)++;
                        NodeMaster mmstack = parse_dfn(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);
                    }
                    break;
                case LPAREN:
                    // parse_expr
                    break;
                case LBRACE:
                    {
                        (*token_cnt)++;
                        NodeMaster mmstack = parse_scope(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);

                        // (*token_cnt)++;
                    }
                    break;
                case IF:
                    {
                        NodeMaster mmstack = parse_if(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);
                        
                        //(*token_cnt)--;
                    }
                    break;
                case EQUAL:
                    {
                        (*token_cnt)--;
                        NodeMaster mmstack = parse_assignment(tokens, token_cnt, mem, memsz);
                        // append it to the stack   
                        sto_mstack(&mstack, &mstacksz, &mmstack);                        
                        // token_cnt--;
                    }
                    break;
                case SCOLON:
                default:
                     (*token_cnt)++;
                     amem(mem, memsz, tokens, token_cnt);
                     break;
            }
            
        /*//amem(mem, memsz, tokens, token_cnt);
        (*token_cnt)++;
        */
        token = tokens[*token_cnt];
        next_token = tokens[(*token_cnt) + 1];
        }
        
    return mstack;
}

// anything that's contained in '{}'
NodeMaster parse_scope(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    // =================================================
    // THIS FUNCTION EXPECTS TO BE ON THE TOKEN AFTER
    // [LBRACE] (A.K.A., THE FIRST TOKEN IN A SCOPE)
    // =================================================
    
    // mstack --> ministack, like a branch in a tree 
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = SCOPE;
    
    Token token = tokens[*token_cnt];
    Token next_token = tokens[(*token_cnt) + 1];
    
    amem(mem, memsz, tokens, token_cnt);
    while (true)
        {   
            // checking if any are terminal
            const enum _TYPE_ TOKEN_TYPE = token.type;
            const enum _TYPE_ NEXT_TOKEN_TYPE = next_token.type;
            printf("in until: %s\n", type_names[tokens[*token_cnt].type]);            
            switch (TOKEN_TYPE)
            {
                case RBRACE:
                    // if this is un-commented, it will always have TYPE: [RPAREN]
                    // at the end of the mstack.
                    
                    /*NodeMaster mmstack = mem->UNION.Nodes.nodes[mem->UNION.Nodes.nodeln - 1];
                    mstacksz += sizeof(mmstack);
                    mstack.UNION.Nodes.nodes = realloc(mstack.UNION.Nodes.nodes, mstacksz);
                    mstack.UNION.Nodes.nodes[mstack.UNION.Nodes.nodeln] = mmstack;
                    mstack.UNION.Nodes.nodeln++;*/
                    (*token_cnt)++;
                    debugp("RETURNING");
                    return mstack;
                case RETURN:
                    {
                        NodeMaster mmstack = parse_return(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);
                        
                        (*token_cnt)--;
                    }
                    break;
                case LBRACKET:
                    {
                        (*token_cnt)--;
                        debugp("asdfasdfdf");
                        NodeMaster mmstack = parse_list_acc(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);
                        debugp("asdfasdfadsf");
                    }
                    break;
                case WHILE:
                    {
                        NodeMaster mmstack = parse_until(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);
                    }
                    break;
                case IDENTIFIER:  
                    if (NEXT_TOKEN_TYPE == LPAREN)
                        {
                            NodeMaster mmstack = parse_func(tokens, token_cnt, mem, memsz);
                            
                            // append it to the stack       
                            sto_mstack(&mstack, &mstacksz, &mmstack);
                            
                        }
                    else if (NEXT_TOKEN_TYPE == LBRACKET)
                        {
                            NodeMaster mmstack = parse_list_acc(tokens, token_cnt, mem, memsz);
                            // (*token_cnt)++;
                            // append it to the stack       
                            // sto_mstack(&mstack, &mstacksz, &mmstack);
                            
                            umem(mem, &mmstack, memsz);
                            break;
                        }
                    // might only need to be (NEXT_TOKEN_TYPE == EQUAL)
                    else if (NEXT_TOKEN_TYPE == EQUAL || NEXT_TOKEN_TYPE == ADD_EQ || NEXT_TOKEN_TYPE == SUB_EQ || NEXT_TOKEN_TYPE == STAR_EQ || NEXT_TOKEN_TYPE == DIV_EQ)
                        {
                            amem(mem, memsz, tokens, token_cnt);
                            NodeMaster mmstack = parse_assignment(tokens, token_cnt, mem, memsz);
                            
                            // append it to the stack       
                            sto_mstack(&mstack, &mstacksz, &mmstack);
                            
                            (*token_cnt)--;
                            break;
                        }
                    else if (NEXT_TOKEN_TYPE == CLASS)
                        {
                            NodeMaster mmstack = parse_class_init(tokens, token_cnt, mem, memsz);
                            
                            umem(mem, &mmstack, memsz);
                            
                            sto_mstack(&mstack, &mstacksz, &mmstack);
                        }
                    else if (NEXT_TOKEN_TYPE == DECIMAL)
                        {
                            NodeMaster mmstack = parse_IDlinker(tokens, token_cnt, mem, memsz);
                        
                            // append it to the stack       
                            
                            (*token_cnt)--;
                            
                            umem(mem, &mmstack, memsz);
                            
                            //token_cnt--;
                            
                            // the final linker may be a function call.
                            // we know if its a function call by whether
                            // there are brackets on the end of it.
                            // if there are, then we call it.
                            if (tokens[*token_cnt].type == RPAREN)
                                {
                                    NodeMaster mmmstack = mem->UNION.Nodes.nodes[mem->UNION.Nodes.nodeln - 1];
                                    sto_mstack(&mstack, &mstacksz, &mmmstack);
                                }
                            (*token_cnt)++;
                            printf("exotomg token %s\n", type_names[tokens[*token_cnt].type]);
                        }
                    else if (NEXT_TOKEN_TYPE == ADD || NEXT_TOKEN_TYPE == SUB || NEXT_TOKEN_TYPE == STAR || NEXT_TOKEN_TYPE == DIV)
                        {
                            // NodeMaster mmstack = parse_expr(tokens, token_cnt, mem, memsz);
                            
                            // append it to the stack       
                            // sto_mstack(&mstack, &mstacksz, &mmstack);
                            debugp("ffffffffffffff");
                            unexpected_after_token(tokens, *token_cnt);
                        }
                    else
                        {

                            // debugp("ffffffffffffff");
                            unexpected_after_token(tokens, *token_cnt);
                        }
                    break;
                case DEF_FN:
                    {
                        //(*token_cnt)++;
                        NodeMaster mmstack = parse_dfn(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);
                    }
                    break;
                case LPAREN:
                    // parse_expr
                    break;
                case LBRACE:
                    {
                        (*token_cnt)++;
                        NodeMaster mmstack = parse_scope(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);

                        // (*token_cnt)++;
                    }
                    break;
                case IF:
                    {
                        NodeMaster mmstack = parse_if(tokens, token_cnt, mem, memsz);
                        
                        // append it to the stack       
                        sto_mstack(&mstack, &mstacksz, &mmstack);
                        
                        //(*token_cnt)--;
                    }
                    break;
                case EQUAL:
                    {
                        (*token_cnt)--;
                        NodeMaster mmstack = parse_assignment(tokens, token_cnt, mem, memsz);
                        // append it to the stack   
                        sto_mstack(&mstack, &mstacksz, &mmstack);                        
                        (*token_cnt)--;
                    }
                    break;
                case SCOLON:
                default:
                    debugp("idk");
                     (*token_cnt)++;

                    debugp("idk");
                    printf("%d\n", *token_cnt);
                     amem(mem, memsz, tokens, token_cnt);

                    debugp("idk");
                     break;
            }
            
        /*//amem(mem, memsz, tokens, token_cnt);
        (*token_cnt)++;
        */
        token = tokens[*token_cnt];
        next_token = tokens[(*token_cnt) + 1];
        }
        
    return mstack;
}

NodeMaster parse_dfn(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    // =================================================
    // THIS FUNCTION EXPECTS TO BE ON [DEF_FN]
    // =================================================
    
    // mstack --> ministack, like a branch in a tree 
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = DEF_FN;
    
    (*token_cnt)++;
    NodeMaster declar = parse_func(tokens, token_cnt, mem, memsz);
    (*token_cnt)++;
    
    sto_mstack(&mstack, &mstacksz, &declar);
    
    // Now we get the main body of the function
    NodeMaster body = parse_scope(tokens, token_cnt, mem, memsz);
    
    sto_mstack(&mstack, &mstacksz, &body);
    
    return mstack;
}

NodeMaster parse_until(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    // =================================================
    // THIS FUNCTION EXPECTS TO BE ON [DEF_FN]
    // =================================================
    
    // mstack --> ministack, like a branch in a tree 
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = LOOP;
    
    (*token_cnt)++;
    NodeMaster cond = _parse_condition(tokens, token_cnt, mem, memsz);
    (*token_cnt)++;
    printf("token type: %s\n", type_names[tokens[*token_cnt].type]);
    sto_mstack(&mstack, &mstacksz, &cond);
    
    // Now we get the main body of the function
    debugp("before scope");
    NodeMaster body = parse_scope(tokens, token_cnt, mem, memsz);
    debugp("after scope");
    sto_mstack(&mstack, &mstacksz, &body);
    
    return mstack;
}

NodeMaster parse_list(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    // =================================================
    // THIS FUNCTION EXPECTS TO BE ON [LBRACKET]
    // =================================================
    
    // mstack --> ministack, like a branch in a tree 
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = LIST;
    
    Token token = tokens[*token_cnt];
    
    while (true)
        {              
            NodeMaster mmstack = parse_expr(tokens, token_cnt, mem, memsz);
                            
            // append it to the stack       
            sto_mstack(&mstack, &mstacksz, &mmstack);
            
            if (tokens[(*token_cnt) - 1].type == RBRACKET) return mstack;
        }
}

NodeMaster parse_list_acc(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = LIST_ACC;
    
    NodeMaster id;
    id.utype = NODE;
    id.UNION.Node.type = tokens[*token_cnt].type;
    _strcpy(&id, tokens[*token_cnt].stor);
    sto_mstack(&mstack, &mstacksz, &id);
    
    (*token_cnt) += 2;
    
    NodeMaster list_indexes = parse_list(tokens, token_cnt, mem, memsz);
    sto_mstack(&mstack, &mstacksz, &list_indexes);
    
    return mstack;  
}

NodeMaster parse_return(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = RETURN;
    
    NodeMaster ret;
    ret.utype = NODE;
    ret.UNION.Node.type = tokens[*token_cnt].type;
    _strcpy(&ret, tokens[*token_cnt].stor);
    sto_mstack(&mstack, &mstacksz, &ret);
    
    (*token_cnt)++;
    
    // RETURNS MUST HAVE () SURROUND THE VALUES
    // E.G.
    // ret (val1, val2 * x);
    NodeMaster ret_vals = parse_expr(tokens, token_cnt, mem, memsz);
    
    sto_mstack(&mstack, &mstacksz, &ret_vals);
    
    return mstack;
}

NodeMaster parse_package(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    // =================================================
    // THIS FUNCTION EXPECTS TO BE ON [PACKAGE_CALL]
    // =================================================
    
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = PACKAGE_CALL;
    
    // there is only one argument it takes after it, which
    // is the name of the file being imported
    (*token_cnt)++;
    NodeMaster package_file;
    package_file.utype = NODE;
    package_file.UNION.Node.type = tokens[*token_cnt].type;
    _strcpy(&package_file, tokens[*token_cnt].stor);
    sto_mstack(&mstack, &mstacksz, &package_file);
    
    // this puts us on an semicolon
    (*token_cnt)++;
    
    return mstack;
}

NodeMaster parse_class(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    // =================================================
    // THIS FUNCTION EXPECTS TO BE ON [DEF_CLS]
    // =================================================
    
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = DEF_CLS;
    
    // grab the class name
    (*token_cnt)++;
    NodeMaster namet;
    namet.utype = NODE;
    namet.UNION.Node.type = tokens[*token_cnt].type;
    _strcpy(&namet, tokens[*token_cnt].stor);
    sto_mstack(&mstack, &mstacksz, &namet);
    
    // check for inheritence
    (*token_cnt)++;
    if (tokens[*token_cnt].type == INHERIT)
        {
            size_t inhrsz = MSTACK_SIZE;
            NodeMaster inhr;
            inhr.utype = NODES;
            inhr.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
            inhr.UNION.Nodes.nodeln = 0;
            inhr.UNION.Nodes.type = INHERITS;
            
            // grab the name of the class it is inheriting
            (*token_cnt)++;
            NodeMaster inhr_name;
            inhr_name.utype = NODE;
            inhr_name.UNION.Node.type = tokens[*token_cnt].type;
            _strcpy(&inhr_name, tokens[*token_cnt].stor);
            
            // store it in inhr
            sto_mstack(&inhr, &inhrsz, &inhr_name);
            sto_mstack(&mstack, &mstacksz, &inhr);
            
            (*token_cnt)++;
        }
    
    // this '++' places us on the first token inside a scope
    (*token_cnt)++;
    if (tokens[*token_cnt].type == METADATA)
        {
            NodeMaster metadata = parse_metadata(tokens, token_cnt, mem, memsz);
            sto_mstack(&mstack, &mstacksz, &metadata);
            // (*token_cnt)++;
        }
        
    NodeMaster class_scope = parse_scope(tokens, token_cnt, mem, memsz);
    sto_mstack(&mstack, &mstacksz, &class_scope);
    
    // (*token_cnt) += 1;
    
    return mstack;
}

NodeMaster parse_class_init(Token *tokens, int *token_cnt, NodeMaster *mem, size_t *memsz)
{
    size_t mstacksz = MSTACK_SIZE;
    NodeMaster mstack;
    mstack.utype = NODES;
    mstack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mstack.UNION.Nodes.nodeln = 0;
    mstack.UNION.Nodes.type = CLASS;
    
    NodeMaster idname;
    idname.utype = NODE;
    idname.UNION.Node.type = tokens[*token_cnt].type;
    _strcpy(&idname, tokens[*token_cnt].stor);
    sto_mstack(&mstack, &mstacksz, &idname);
    // its 2 cus we're skipping over ':='
    (*token_cnt) += 2;
    // class name
    char *class_name = tokens[*token_cnt].stor;
    NodeMaster class;
    class.utype = NODE;
    class.UNION.Node.type = tokens[*token_cnt].type;
    _strcpy(&class, tokens[*token_cnt].stor);
    sto_mstack(&mstack, &mstacksz, &class);
    (*token_cnt)++;
    
    return mstack;
}

NodeMaster stack(List *tokens, LineMapping *_line_info)
{
    line_info = _line_info;
    Token *_tokens = (Token *)tokens->element;
    int token_cnt = 0;
    int *ptoken_cnt = &token_cnt;
    
    // initialize the entire stack (PROGRAM refers to an entire file) 
    size_t stacksz = MSTACK_SIZE;
    NodeMaster _stack;
    _stack.utype = NODES;
    _stack.UNION.Nodes.type = PROGRAM;
    _stack.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    _stack.UNION.Nodes.nodeln = 0;
    
    // initialize the entire memory stack
    size_t memsz = MSTACK_SIZE;
    NodeMaster mem;
    mem.utype = NODES;
    mem.UNION.Nodes.type = MEMORY;
    mem.UNION.Nodes.nodes = alloc(MSTACK_SIZE);
    mem.UNION.Nodes.nodeln = 0;
    
    bool memupdated = false;
    
    Token token = _tokens[token_cnt];
    Token next_token = _tokens[token_cnt + 1];
    
    //amem(&mem, &memsz, _tokens, ptoken_cnt);
    amem(&mem, &memsz, _tokens, ptoken_cnt);
    while (token_cnt < tokens->length - 2)
        {       
            // checking if any are terminal
            const enum _TYPE_ TOKEN_TYPE = token.type;
            const enum _TYPE_ NEXT_TOKEN_TYPE = next_token.type;
            
            // always update memory with each token
            //    we first create a Node for the current token
            //if (!memupdated) amem(&mem, &memsz, _tokens, ptoken_cnt);
            //else memupdated = false;
            
            // so far this 'amem' seems to have fixed a small bug,
            // but if a new big appears, try removing this.
            // it will introduce another bug, but idk, good luck
            // future me 
            //amem(&mem, &memsz, _tokens, ptoken_cnt);
            // printf("TOKEN TYPE: %s\n", type_names[_tokens[token_cnt].type]);
            switch (TOKEN_TYPE)
            {
                case IDENTIFIER:
                    if (NEXT_TOKEN_TYPE == LPAREN)
                        {
                            NodeMaster func = parse_func(_tokens, ptoken_cnt, &mem, &memsz);
                            
                            // append it to the stack       
                            sto_mstack(&_stack, &stacksz, &func);
                            
                        }
                    else if (NEXT_TOKEN_TYPE == LBRACKET)
                        {
                            NodeMaster mstack = parse_list_acc(_tokens, ptoken_cnt, &mem, &memsz);
                            // append it to the stack   
                            umem(&mem, &mstack, &memsz);
                            //token_cnt--;
                            //token_cnt++;
                        }
                    else if (NEXT_TOKEN_TYPE == EQUAL || NEXT_TOKEN_TYPE == ADD_EQ || NEXT_TOKEN_TYPE == SUB_EQ || NEXT_TOKEN_TYPE == STAR_EQ || NEXT_TOKEN_TYPE == DIV_EQ)
                        {
                            NodeMaster mstack = parse_assignment(_tokens, ptoken_cnt, &mem, &memsz);
                            // append it to the stack   
                            sto_mstack(&_stack, &stacksz, &mstack);
                            
                            // ========================
                            // ========================
                            // THIS FIXED A STUPID BUG
                            // ========================
                            // ========================
                            token_cnt--;
                        }
                    else if (NEXT_TOKEN_TYPE == DECIMAL)
                        {
                            NodeMaster mstack = parse_IDlinker(_tokens, ptoken_cnt, &mem, &memsz);
                        
                            // append it to the stack       
                            
                            umem(&mem, &mstack, &memsz);
                            token_cnt--;
                            
                            // the final linker may be a function call.
                            // we know if its a function call by whether
                            // there are brackets on the end of it.
                            // if there are, then we call it.
                            if (_tokens[token_cnt].type == RPAREN)
                                {
                                    NodeMaster mmstack = mem.UNION.Nodes.nodes[mem.UNION.Nodes.nodeln - 1];
                                    sto_mstack(&_stack, &stacksz, &mmstack);
                                }
                            
                            //printf("exiting token: %s\n", type_names[_tokens[token_cnt].type]);
                        }
                    else if (NEXT_TOKEN_TYPE == ADD || NEXT_TOKEN_TYPE == SUB || NEXT_TOKEN_TYPE == STAR || NEXT_TOKEN_TYPE == DIV)
                        {                        
                            // NodeMaster mstack = parse_expr(_tokens, ptoken_cnt, &mem, &memsz);
                            
                            // append it to the stack       
                            // sto_mstack(&_stack, &stacksz, &mstack);
                            unexpected_after_token(_tokens, token_cnt);
                        }
                    else if (NEXT_TOKEN_TYPE == CLASS)
                        {
                            NodeMaster mstack = parse_class_init(_tokens, ptoken_cnt, &mem, &memsz);
                            // append it to the stack   
                            sto_mstack(&_stack, &stacksz, &mstack);
                            
                            //token_cnt++;
                        }
                    else
                        {
                            unexpected_after_token(_tokens, token_cnt);
                        }
                    break;
                case PACKAGE:
                    {
                        NodeMaster mstack = parse_package(_tokens, ptoken_cnt, &mem, &memsz);
                        
                        sto_mstack(&_stack, &stacksz, &mstack);
                            
                        //token_cnt++;
                    }
                    break;
                case WHILE:
                    {
                        NodeMaster mstack = parse_until(_tokens, ptoken_cnt, &mem, &memsz);
                        
                        // append it to the stack
                        debugp("going in until");
                        sto_mstack(&_stack, &stacksz, &mstack);
                        
                        // token_cnt++;
                    }
                    break;
                case DEF_CLS:
                    {
                        NodeMaster mstack = parse_class(_tokens, ptoken_cnt, &mem, &memsz);
                        
                        // append it to the stack       
                        sto_mstack(&_stack, &stacksz, &mstack);
                        // token_cnt--;
                    }
                    break;
                case IF:
                    NodeMaster __mstack = parse_if(_tokens, ptoken_cnt, &mem, &memsz);
                    
                    // append it to the stack       
                    sto_mstack(&_stack, &stacksz, &__mstack);
                    
                    // token_cnt++;
                    break;
                case DEF_FN:
                    {
                        NodeMaster mstack = parse_dfn(_tokens, ptoken_cnt, &mem, &memsz);
                        
                        sto_mstack(&_stack, &stacksz, &mstack);
                    }
                    break;
                case LPAREN:
                    // parse_expr
                    break;
                case LBRACE:
                    debugp("going in");
                    token_cnt++;
                    NodeMaster _mstack = parse_scope(_tokens, ptoken_cnt, &mem, &memsz);
                    debugp("helloooo");
                    
                    // append it to the stack
                    debugp("going in");     
                    sto_mstack(&_stack, &stacksz, &_mstack);

                    // token_cnt++;
                    printf("after parse_scope in stack: %s\n", type_names[_tokens[token_cnt].type]);
                    break;
                    
                case EQUAL:
                    {
                        token_cnt--;
                        NodeMaster mstack = parse_assignment(_tokens, ptoken_cnt, &mem, &memsz);
                        // append it to the stack   
                        sto_mstack(&_stack, &stacksz, &mstack);
                        
                        token_cnt--;
                    }
                    break;
                /*case SCOLON:
                    {
                        NodeMaster mstack = mem.UNION.Nodes.nodes[mem.UNION.Nodes.nodeln - 1];
                        stacksz += sizeof(mstack);
                        _stack.UNION.Nodes.nodes = realloc(_stack.UNION.Nodes.nodes, stacksz);
                        _stack.UNION.Nodes.nodes[_stack.UNION.Nodes.nodeln] = mstack;
                        _stack.UNION.Nodes.nodeln++;
                    }
                    break;*/
                case SCOLON:
                default:
                    token_cnt++;
                    amem(&mem, &memsz, _tokens, ptoken_cnt);
                    break;
            }
            
        token = _tokens[token_cnt];
        next_token = _tokens[token_cnt + 1];
        }
        
    return _stack;
}

static void unexpected_after_token(Token *_tokens, int token_cnt)
{
    char *args[4];
    args[0] = "Expected '(', '=' or linker, but found ";
    char *found_token = alloc(strlen(_tokens[token_cnt + 1].stor) + 1);
    cinto_surr(_tokens[token_cnt + 1].stor, found_token, '\'');
    int token_num = token_cnt + 1;
    int err_line = line_of(&token_num, line_info);
    char cerr_line[6];
    snprintf(cerr_line, sizeof(cerr_line), "%d", err_line);
    
    args[1] = found_token;

    args[2] = " at line ";
    args[3] = cerr_line;
    raise(line_info, err_line, args, 4, token_cnt, _tokens);
}


static void expected_this_instead(int token_num, char *expected, Token *tokens)
{
    char *errs[4];
    char *errm = "Expected ";
    errs[0] = errm; 

    errs[1] = expected;

    char *errm2 = " at line ";
    errs[2] = errm2;

    int err_line = line_of(&token_num, line_info);
    char cerr_line[6];
    snprintf(cerr_line, sizeof(cerr_line), "%d", err_line);
    errs[3] = cerr_line;
    raise(line_info, err_line, errs, 4, token_num, tokens);
}

static void general_err(char *errm)
{
    char *errs[1];
    errs[0] = errm;
    Token empty;
    raise(line_info, 0, errs, 1, 0, &empty);
}
