#include "lexer_token_stack.h"
#include "stdlib.h"

lexer_token_stack_t* lexer_token_stack_create( )
{
    lexer_token_stack_t *st = calloc(1, sizeof(lexer_token_stack_t));
    lexer_token_stack_init( st );
    return st;
}

void lexer_token_stack_init(lexer_token_stack_t* st)
{
    st->top = 0;
    for( size_t i = 0; i < LEXER_TOKEN_STACK_SIZE; i++ )
    {
        st->mem[i] = NULL;
    }
}

token_t *lexer_token_stack_top(lexer_token_stack_t* st)
{
    return st->mem[st->top-1];
}

bool lexer_token_stack_pop(lexer_token_stack_t* st)
{
    if( lexer_token_stack_is_empty(st) )
    {
        return false;
    }

    free(st->mem[st->top]);
    st->mem[st->top] = NULL;

    return false;
}

bool lexer_token_stack_push(lexer_token_stack_t* st, const token_t* token )
{
    if(lexer_token_stack_is_full(st))
    {
        return false;
    }

    st->mem[st->top++] = (token_t*)token;

    return true;
}

bool lexer_token_stack_is_full(lexer_token_stack_t* st)
{
    return st->top == LEXER_TOKEN_STACK_SIZE;
}

bool lexer_token_stack_is_empty(lexer_token_stack_t* st)
{
    return st->top == 0;
}

bool lexer_token_stack_release(lexer_token_stack_t* st)
{
    while(lexer_token_stack_is_empty(st) == false)
    {
        lexer_token_stack_pop(st);
    }

    return true;
}