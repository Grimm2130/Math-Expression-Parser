#include "token.h"
#include <stdlib.h>
#include <string.h>

static void token_str_load( token_t *token, const char* src, const size_t cap );

static void token_init( token_t* token )
{
    token->type = TOKEN_T_UNK;
    memset( &(token->val.str), 0, sizeof(token->val.str) );
}

static token_t* token_create()
{
    token_t* token = calloc(1, sizeof(token_t));
    token_init(token);
    return token;
}

token_t *token_create_char( const char* ex, const size_t cap )
{
    token_t* token = token_create();
    token->type = TOKEN_T_CHAR;
    token->val.c = *ex;
    return token;
}

token_t *token_create_space( const char* ex, const size_t cap )
{
    token_t* token = token_create();
    token->type = TOKEN_T_SPACE;
    token->val.c = *ex;
    return token;
}

token_t *token_create_num( const char* ex, const size_t cap )
{
    token_t* token = token_create();
    token->type = TOKEN_T_NUM;
    token_str_load(token, ex, strlen(ex) );
    return token;
}

token_t *token_create_op( const char* ex, const size_t cap )
{
    token_t* token = token_create();
    token->type = TOKEN_T_OP;
    token_str_load(token, ex, strlen(ex) );
    return token;
}

token_t *token_create_id( const char* ex, const size_t cap )
{
    token_t* token = token_create();
    token->type = TOKEN_T_ID;
    token_str_load(token, ex, strlen(ex) );
    return token;
}

token_t *token_create_str( const char* ex, const size_t cap )
{
    token_t* token = token_create();
    token->type = TOKEN_T_STR;
    token_str_load(token, ex, strlen(ex) );
    return token;
}

static void token_str_load( token_t *token, const char* src, const size_t cap )
{
    size_t cpy_len = TOKEN_BUF_LEN < cap ? TOKEN_BUF_LEN : cap;
    token->val.str.len = cpy_len;
    memcpy( token->val.str.buf, src, cpy_len );
}