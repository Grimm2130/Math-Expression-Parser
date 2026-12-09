#include "parser.h"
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
            parser_t* parser = parser_create();

            lexer_tokenize(lexer, InputBuffer, strlen(InputBuffer) );

            if(parser_process_tokens(parser, lexer) == 0 )
            {
                #ifdef DEBUG
                // printf("Infix: %s", parser_dump_nodes_infix(parser));
                // printf("--------\n");
                // printf("--------\n");
                // printf("Postfix: %s", parser_dump_nodes_postfix(parser));
                #endif
                
                printf("Result: %s\n", parser_eval(parser));

            }

            lexer_release(lexer);
            parser_release(parser);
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