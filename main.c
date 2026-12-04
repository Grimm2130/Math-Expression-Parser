#include "lexer.h"
#include "token.h"
#include <stdio.h>
#include <string.h>

#define INPUT_BUFFER_SIZE   1024U

static char InputBuffer[INPUT_BUFFER_SIZE];

static size_t read_input(char* const inBuf, const size_t cap );
static void print_tag();

int main(int argc, char const *argv[])
{
    while(1)
    {
        print_tag();

        // read in characters
        if(read_input(InputBuffer, INPUT_BUFFER_SIZE))
        {
            // Lex the characters
            token_t * token;
            lexer_t *lexer = lexer_create();

            lexer_tokenize(lexer, InputBuffer, strlen(InputBuffer) );

            token = lexer_token_iter_get_next(lexer, true);
            
            while (token)
            {
                printf("# %s\n", token_fmt_str(token));
                token = lexer_token_iter_get_next(lexer, false);
            }

            lexer_release(lexer);
        }
    }

    return 0;
}


static size_t read_input(char* const inBuf, const size_t cap )
{
    if( fgets(inBuf, cap, stdin) )
    {
        return strlen(inBuf);
    }
    else
    {
        // ? WHAT?
    }

    return 0;
}

static void print_tag()
{
    printf("[MEP] Enter Expression: ");
}