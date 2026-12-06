#if !defined(__LEXER_TOKEN_STACK_H__)
#define __LEXER_TOKEN_STACK_H__

#include <stdio.h>
#include <stdbool.h>

typedef struct token token_t;

#define LEXER_TOKEN_STACK_SIZE 1024U

typedef struct lexer_token_stack
{
    size_t top;
    token_t * mem[LEXER_TOKEN_STACK_SIZE];
} lexer_token_stack_t;

lexer_token_stack_t* lexer_token_stack_create( );
void lexer_token_stack_init(lexer_token_stack_t* st);
token_t *lexer_token_stack_top(lexer_token_stack_t* st);
bool lexer_token_stack_pop(lexer_token_stack_t* st);
bool lexer_token_stack_push(lexer_token_stack_t* st, const token_t* token );
bool lexer_token_stack_is_full(lexer_token_stack_t* st);
bool lexer_token_stack_is_empty(lexer_token_stack_t* st);
bool lexer_token_stack_release(lexer_token_stack_t* st);

#endif // __LEXER_TOKEN_STACK_H__
