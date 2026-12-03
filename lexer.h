#if !defined(__LEXER_H__)
#define __LEXER_H__

#define     TOKEN_LIST_SIZE   (1024U * 8U)
#define     LEXER_ERR_STR_SIZE (255U)  

#include <stdio.h>
#include <stdint.h>

typedef struct token token_t;

typedef struct 
{
    char flt_code;
    char err_str[LEXER_ERR_STR_SIZE];
    
    struct 
    {
        size_t front, rear, count;
        token_t* tokens[TOKEN_LIST_SIZE];
    } token_list;
} lexer_t;

lexer_t* lexer_create();
size_t lexer_tokenize( lexer_t* lexer, const char* input, const size_t len );
void lexer_release( lexer_t* lexer );

#endif // __LEXER_H__
