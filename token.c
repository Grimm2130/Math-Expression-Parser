#include "token.h"
#include <stdlib.h>
#include <string.h>

static void token_str_load( token_t *token, const char* src, const size_t len );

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

token_t *token_create_char( const char* ex, const size_t len )
{
    token_t* token = token_create();
    token->type = TOKEN_T_CHAR;
    token->val.c = *ex;
    return token;
}

token_t *token_create_space( )
{
    token_t* token = token_create();
    token->type = TOKEN_T_SPACE;
    token->val.c = ' ';
    return token;
}

token_t *token_create_newline( )
{
    token_t* token = token_create();
    token->type = TOKEN_T_NEWLINE;
    token->val.c = '\n';
    return token;
}

token_t *token_create_num( const char* ex, const size_t len )
{
    token_t* token = token_create();
    token->type = TOKEN_T_NUM;
    token_str_load(token, ex, len );
    return token;
}

token_t *token_create_op( const char* ex, const size_t len )
{
    token_t* token = token_create();
    token->type = TOKEN_T_OP;
    token_str_load(token, ex, len );
    return token;
}

token_t *token_create_id( const char* ex, const size_t len )
{
    token_t* token = token_create();
    token->type = TOKEN_T_ID;
    token_str_load(token, ex, len );
    return token;
}

token_t *token_create_parenthesis_open()
{
    token_t* token = token_create();
    token->type = TOKEN_T_PARENTHESIS_OPEN;
    token->val.c = '(';
    return token;
}

token_t *token_create_parenthesis_close()
{
    token_t* token = token_create();
    token->type = TOKEN_T_PARENTHESIS_CLOSE;
    token->val.c = '(';
    return token;
}

token_t *token_create_str( const char* ex, const size_t len )
{
    token_t* token = token_create();
    token->type = TOKEN_T_STR;
    token_str_load(token, ex, len );
    return token;
}

static void token_str_load( token_t *token, const char* src, const size_t len )
{
    size_t cpy_len = TOKEN_BUF_LEN < len ? TOKEN_BUF_LEN : len;
    token->val.str.len = cpy_len;
    memcpy( token->val.str.buf, src, cpy_len );
}

const char * token_fmt_str( const token_t* token )
{
    static char buf[256];

    switch (token->type)
    {
        case TOKEN_T_CHAR:
        case TOKEN_T_SPACE:
        case TOKEN_T_NEWLINE:
            snprintf(buf, 256, "{%s, '%c'}", "-", token->val.c );
        break;
        
        case TOKEN_T_NUM:
        case TOKEN_T_OP:
        case TOKEN_T_ID:
        case TOKEN_T_STR:
            snprintf(buf, 256, "{%s, '%s'}", "-", token->val.str.buf );
            break;
            
            
        case TOKEN_T_UNK:
        default:
            snprintf(buf, 256, "{UNKNOWN, '--'}");
        break;
    }

    return buf;
}