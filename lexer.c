#include "lexer.h"
#include "lexer_utils.h"
#include "token.h"
#include <stdlib.h>
#include <errno.h>


static void lexer_init(lexer_t* lexer);
static void lexer_token_list_init(lexer_t* lexer);
static token_t* lexer_token_list_get_front(lexer_t* lexer);
static void lexer_token_list_pop_front(lexer_t* lexer);
static void lexer_token_list_append(lexer_t* lexer, const token_t* token );
static token_t* lexer_get_next_token(lexer_t* lexer, const char *input, const size_t size, size_t *skip_len );

lexer_t* lexer_create()
{
    lexer_t* lexer = calloc(1, sizeof(lexer_t));
    lexer_init(lexer);
    return lexer;
}

size_t lexer_tokenize( lexer_t* lexer, const char* input, const size_t len )
{
    
    size_t token_size = 0;
    size_t offset = 0;
    token_t *token;

    while( ( len - offset ) > 0 )
    {
        // get next token
        token = lexer_get_next_token(lexer, input + offset, len - offset, &token_size );

        // Validate token and append to list
        if( token )
        {
            lexer_token_list_append( lexer, token );
            token = NULL;
        }
        
        offset += token_size;
        token_size = 0;
    }

    return offset;
}

void lexer_token_stream_reset(lexer_t* lexer)
{
    lexer->token_streamer_state.just_reset = true;
    lexer->token_streamer_state.idx = lexer->token_list.front;
    lexer->token_streamer_state.curr_token = lexer->token_streamer_state.curr_token = lexer->token_list.tokens[lexer->token_streamer_state.idx];

}

token_t* lexer_token_stream_prev(lexer_t* lexer)
{
    if( lexer->token_streamer_state.just_reset )
    {
        lexer->token_streamer_state.just_reset = false;
        lexer->token_streamer_state.curr_token = lexer->token_list.tokens[lexer->token_streamer_state.idx];
    }
    else
    {
        // Can get prev element
        if( (lexer->token_streamer_state.idx > 0) && lexer->token_streamer_state.idx > lexer->token_list.front - 1 )
        {
            lexer->token_streamer_state.curr_token = lexer->token_list.tokens[--lexer->token_streamer_state.idx];
        }
        else
        {
            lexer->token_streamer_state.curr_token = NULL;
        }
    }
    
    return lexer->token_streamer_state.curr_token;
}

token_t* lexer_token_stream_curr(lexer_t* lexer)
{
    if( lexer->token_streamer_state.just_reset )
    {
        lexer->token_streamer_state.just_reset = false;
    }
    
    // ;
    
    return lexer->token_streamer_state.curr_token;
}

token_t* lexer_token_stream_next(lexer_t* lexer)
{
    if( lexer->token_streamer_state.just_reset )
    {
        lexer->token_streamer_state.just_reset = false;
        lexer->token_streamer_state.curr_token = lexer->token_list.tokens[lexer->token_streamer_state.idx];
    }
    else
    {
        // Can get next element
        if( lexer->token_streamer_state.idx < lexer->token_list.rear - 1 )
        {
            lexer->token_streamer_state.curr_token = lexer->token_list.tokens[++lexer->token_streamer_state.idx];
        }
        else
        {
            lexer->token_streamer_state.curr_token = NULL;
        }
    }
    
    return lexer->token_streamer_state.curr_token;
}

void lexer_release( lexer_t* lexer )
{
    token_t * token;
    while( lexer->token_list.count )
    {
        lexer_token_list_pop_front(lexer);
    }
}

static void lexer_init(lexer_t* lexer)
{
    lexer->flt_code = 0;
    lexer->err_str[0] = 0;
    lexer_token_list_init(lexer);
    lexer->token_streamer_state.just_reset = false;
    lexer->token_streamer_state.idx = 0;
    lexer->token_streamer_state.curr_token = NULL;
}

static void lexer_token_list_init(lexer_t* lexer)
{

}

static token_t* lexer_token_list_get_front(lexer_t* lexer)
{
    return lexer->token_list.tokens[lexer->token_list.front];
}

static void lexer_token_list_pop_front(lexer_t* lexer)
{
    if(lexer->token_list.tokens[lexer->token_list.front])
    {
        free(lexer->token_list.tokens[lexer->token_list.front++]);
        lexer->token_list.count--;
    }
}

static void lexer_token_list_append(lexer_t* lexer, const token_t* token )
{
    if( lexer->token_list.count < TOKEN_LIST_SIZE-1 )
    {
        lexer->token_list.tokens[lexer->token_list.rear++] = (token_t*)token;
        lexer->token_list.count++;
    }
    else
    {
        errno = ENOMEM;
        perror("Lexer List is full");
        exit(ENOMEM);
    }
}

static token_t* lexer_get_next_token(lexer_t* lexer, const char *input, const size_t size, size_t *skip_len )
{
    size_t i = 0, j;

    token_t * token = NULL;
    *skip_len = 0;

    switch( input[i] )
    {
    // char case
    case '\'':
        j = i + 1;

        if( size >= 3 )
        {
            if( IS_ALPHANUM(input[j]) && input[j+1] == '\'' )
            {
                j++;
                token = token_create_char(input, 3);
                *skip_len = 3;
            }
        }
    break;

    // string case
    case '\"':
        j = i + 1;

        while( IS_ALPHANUM(input[j]) ) j++;
        
        if( input[j] == '\"' )
        {
            j++;
            token = token_create_str( input, j );
            *skip_len = j - i;
        }

    break;

    case ' ':

        token = token_create_space();
        *skip_len = 1;
        
    break;

    case '\n':

        token = token_create_newline();
        *skip_len = 1;
        
    break;

    case '(':
        token = token_create_parenthesis_open();
        *skip_len = 1;
    break;

    case ')':
        token = token_create_parenthesis_close();
        *skip_len = 1;
    break;
    
    // number case
    LEXER_NUM_CASE:
    {
        char base = 'd';        // decimal
        
        j = i + 1;

        // check for hex number (0x...)
        if( input[i] == '0' )
        {
            if( size > 1 )
            {
                if( input[j] == 'x' || input[j] == 'X' )
                {
                    base = 'h';  // octal
                }   
                else
                {
                    base = 'o';  // octal
                }
                j++;
            }
        }

        if(base == 'o')
        { 
            while( IS_OCTAL(input[j])  ) j++;
        }
        else if(base == 'h') 
        {
            while( IS_HEX(input[j])  ) j++;
        }
        else
        {
            while( IS_NUM(input[j])  ) j++;
        } 

        token = token_create_num( input, j );
        *skip_len = j - i;
        
    }
    break;

    // identifier case
    LEXER_ALPHAL_CASE
    LEXER_ALPHAU_CASE
        j = i + 1;

        while( IS_ALPHANUM(input[j]) ) j++;

        token = token_create_id( input, j );
        *skip_len = j - i;

    break;

    // operator case
    LEXER_OPERATOR
        j = i + 1;
        token = token_create_op( input, j );
        *skip_len = j - i;
    break;
    }
    
    return token;
}