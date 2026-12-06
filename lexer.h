#if !defined(__LEXER_H__)
#define __LEXER_H__

#define     TOKEN_LIST_SIZE   (1024U * 8U)
#define     LEXER_ERR_STR_SIZE (255U)  

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct token token_t;

typedef struct lexer
{
    char flt_code;
    char err_str[LEXER_ERR_STR_SIZE];

    struct 
    {
        size_t front, rear, count;
        token_t* tokens[TOKEN_LIST_SIZE];
    } token_list;

    struct
    {
        bool just_reset;
        int idx;
        token_t* curr_token;
    } token_streamer_state;
} lexer_t;

lexer_t* lexer_create();
size_t lexer_tokenize( lexer_t* lexer, const char* input, const size_t len );
void lexer_token_stream_reset(lexer_t* lexer);
token_t* lexer_token_stream_prev(lexer_t* lexer);
token_t* lexer_token_stream_curr(lexer_t* lexer);
token_t* lexer_token_stream_next(lexer_t* lexer);
void lexer_release( lexer_t* lexer );

#endif // __LEXER_H__
