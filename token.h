#if !defined(__TOKEN_H__)
#define __TOKEN_H__

#include <stdio.h>
#include <stdint.h>

#define TOKEN_BUF_LEN   124

typedef enum 
{
    TOKEN_T_CHAR,       // character
    TOKEN_T_SPACE,       // Space
    TOKEN_T_NEWLINE,        // NewLine
    TOKEN_T_NUM,        // numerical
    TOKEN_T_OP,        // basic Operator
    TOKEN_T_ID,        // Identifer
    TOKEN_T_STR,        // String
    TOKEN_T_PARENTHESIS_OPEN,
    TOKEN_T_PARENTHESIS_CLOSE,
    TOKEN_T_UNK        // Unkown

} TokenType;

typedef struct token
{
    // TYPE
    TokenType type;

    // VAL
    union
    {
        char c;
        struct
        {
            size_t len;
            char buf[TOKEN_BUF_LEN];
        } str;
    } val;
    
} token_t;

token_t *token_create_char( const char* ex, const size_t size );
token_t *token_create_space( );
token_t *token_create_newline( );
token_t *token_create_num( const char* ex, const size_t size );
token_t *token_create_op( const char* ex, const size_t size );
token_t *token_create_id( const char* ex, const size_t size );
token_t *token_create_parenthesis_open();
token_t *token_create_parenthesis_close();
token_t *token_create_str( const char* ex, const size_t size );

const char * token_fmt_str( const token_t* );

#endif // __TOKEN_H__
