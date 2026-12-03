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