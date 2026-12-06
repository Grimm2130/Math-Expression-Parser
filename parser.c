#include "dll.h"
#include "mexp_tree.h"
#include "token.h"
#include "lexer.h"
#include "parser.h"
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

/*
*	================================== PARSER_NODE ==================================
*/

#define PARSER_REPR_LEN 50U

typedef enum 
{
    PARSER_NODE_C_OP,
    PARSER_NODE_C_INT,
    PARSER_NODE_C_FLT,
    PARSER_NODE_C_DBL,
    PARSER_NODE_C_VAR,         // variable representing a constant or expression
} parser_node_class;

typedef enum 
{
    PARSER_OP_T_PLUS,
    PARSER_OP_T_MINUS,
    PARSER_OP_T_MUL,
    PARSER_OP_T_DIV,
    PARSER_OP_T_POW,
    PARSER_OP_T_SQRT,
    PARSER_OP_T_MAX,
    PARSER_OP_T_MIN,
    PARSER_OP_T_NONE,
} parser_operator_type;


typedef struct parser_node
{
    parser_node_class _class;

    union
    {
        parser_operator_type op;    
        union
        {
            uint64_t _int;
            float   _flt;
            double  _dbl;
            struct
            {
                char name[PARSER_REPR_LEN + 1];
                void *data;
            } var;
        } val;
    } data;

} parser_node_t;

#define PARSER_NODE_SIZE    (sizeof(parser_node_t))
#define PARSER_NODE_IS_OP(node_ptr)   ((node_ptr)->_class == PARSER_NODE_C_OP)

static parser_node_t* parser_node_create_op( const parser_operator_type type );
static parser_node_t* parser_node_create_int( const char* str, const size_t len );
static parser_node_t* parser_node_create_flt();
static parser_node_t* parser_node_create_dbl();
static parser_node_t* parser_node_create_var();
static void parser_node_init( parser_node_t* a );
static bool parser_node_cmp( parser_node_t* a, parser_node_t* b );
static void parser_node_release( parser_node_t* a );

static inline char parser_node_get_op_presc( const parser_operator_type type );
static inline char parser_node_get_op_assoc( const parser_operator_type type );


static parser_node_t* parser_node_create_op( const parser_operator_type type )
{
    parser_node_t *node = calloc(1, PARSER_NODE_SIZE );
    node->_class = PARSER_NODE_C_OP;
    node->data.op = type;
    return node;
}

static parser_node_t* parser_node_create_int( const char* str, const size_t len )
{
    uint64_t val = 0;
    
    parser_node_t *node = calloc(1, PARSER_NODE_SIZE );
    node->_class = PARSER_NODE_C_INT;

    for( size_t i = 0; i < len; i++ )
    {
        val *= 10;
        val += (str[i] - '0');
    }

    node->data.val._int = val;

    return node;
}

static parser_node_t* parser_node_create_flt()
{
    return NULL;
    
}

static parser_node_t* parser_node_create_dbl()
{
    return NULL;
}

static parser_node_t* parser_node_create_var()
{
    return NULL;
}


static bool parser_node_cmp( parser_node_t* a, parser_node_t* b )
{
    if( a->_class != b->_class )
    {
        switch(a->_class)
        {
            case PARSER_NODE_C_OP:
            {
                if(a->data.op == b->data.op ) return true;
            }
            break;
            
            case PARSER_NODE_C_INT:
            {
                if(a->data.val._int == b->data.val._int ) return true;
            }
            break;
            
            case PARSER_NODE_C_FLT:
            {
                if(a->data.val._flt == b->data.val._flt ) return true;
            }
            break;
            
            case PARSER_NODE_C_DBL:
            {
                if(a->data.val._dbl == b->data.val._dbl ) return true;
                return 0;
            }
            break;

            case PARSER_NODE_C_VAR:
            {
                if (strcmp( a->data.val.var.name, b->data.val.var.name ) == 0)
                {
                    return a->data.val.var.data == b->data.val.var.data;
                }
            }
            break;

            default:
            break;
        }
    }

    return false;
}

static inline char parser_node_get_op_presc( const parser_operator_type type )
{
    switch (type)
    {
        case PARSER_OP_T_PLUS:
        case PARSER_OP_T_MINUS:
            return 1;

        case PARSER_OP_T_MUL:
        case PARSER_OP_T_DIV:
            return 2;

        case PARSER_OP_T_POW:
        case PARSER_OP_T_SQRT:
        case PARSER_OP_T_MAX:
        case PARSER_OP_T_MIN:
            return 3;
        
        case PARSER_OP_T_NONE:
        default:
            return 127;
    }
}

static inline char parser_node_get_op_assoc( const parser_operator_type type )
{
    switch (type)
    {
        case PARSER_OP_T_PLUS:
        case PARSER_OP_T_MINUS:
        case PARSER_OP_T_MUL:
        case PARSER_OP_T_DIV:
            return 0;

        case PARSER_OP_T_POW:
        case PARSER_OP_T_SQRT:
        case PARSER_OP_T_MAX:
        case PARSER_OP_T_MIN:
            return 1;
        
        case PARSER_OP_T_NONE:
        default:
            return 127;
    }
}

/*
*	================================== PARSER ==================================
*/

static int dll_parser_node_cmp( void* a, void* b);
static bool dll_parser_node_match( void* a, void* b);
static void dll_parser_node_release( void* a);

static int parser_generate_postfix_sequence(parser_t*);
static int parser_generate_expression_tree(parser_t*);
static int parser_validate(parser_t*);

parser_t *parser_create()
{
    parser_t *parser = calloc(1, sizeof(parser_t));
    parser_init(parser);
    return parser;
}

void parser_init(parser_t * parser)
{
    parser->flt_code = 0;
    parser->err_str[0] = 0;
    parser->exp = NULL;
    parser->nodes = dll_create( PARSER_NODE_SIZE, dll_parser_node_cmp, dll_parser_node_match, NULL );
    parser->nodes_postfix = dll_create( PARSER_NODE_SIZE, dll_parser_node_cmp, dll_parser_node_match, NULL );
}


int parser_process_token( parser_t* parser, lexer_t* lexer )
{
    parser_node_t * node;
    token_t * p_token = NULL;
    token_t * c_token;
    token_t * n_token;

    
    while((c_token = lexer_token_stream_next(lexer)))
    {
        switch( c_token->type )
        {
            case TOKEN_T_CHAR:
            {
                // pass
            }
            break;

            case TOKEN_T_SPACE:
            {
                // SKIP
            }
            break;

            case TOKEN_T_NEWLINE:
            {
                // SKIP
            }
            break;

            case TOKEN_T_NUM:
            {
                // Check for hex or octal numbers
                if( c_token->val.str.buf[0] == '0' && c_token->val.str.len > 1 )
                {
                    // Hex number
                    if( c_token->val.str.buf[1] == 'x' )
                    {
                        // process hex
                    }
                    else
                    {
                        // process octal
                    }
                }
                else
                {
                    
                    // if((n_token = lexer_token_stream_next(lexer)) ) 
                    // Check for floating point
                    node = parser_node_create_int( c_token->val.str.buf, c_token->val.str.len );
                    dll_append( parser->nodes, node );
                }
            }
            break;

            case TOKEN_T_OP:
            {
                // Handle basic operators
                switch (c_token->val.c)
                {
                    case '+':

                    case '-':
                    case '*':
                    case '/':
                    case '^':
                
                    default:
                    case '>':
                    case '<':
                    case '|':
                    case '&':
                }
            }
            break;

            case TOKEN_T_ID:
            {
                // Check of advanced operators (min, max, sqrt, pow, ...)

                // else handle variables
            }
            break;

            case TOKEN_T_STR:
            {
                // SKIP
            }
            break;

            case TOKEN_T_UNK:
            {
                // !ERROR
            }
            break;

        }
        // p_token = c_token;
    }

    return 0;
}

static int parser_generate_postfix_sequence(parser_t* parser)
{
    char c_pres, p_pres;
    int op_idx = -1;
    // int num_idx = -1;
    parser_node_t *c_node;
    parser_node_t *p_node;
    static parser_node_t* ops[100];
    // static parser_node_t* nums[100];
    dll_t *infix =  parser->nodes;
    dll_t *postfix =  parser->nodes_postfix;

    dll_iterator_reset( infix );

    while( (c_node = dll_iterator_curr( infix ) ) )
    {
        c_pres = parser_node_get_op_presc(c_node->data.op);

        if(PARSER_NODE_IS_OP(c_node))
        {
            // left associative
            if( parser_node_get_op_assoc(c_node->data.op) == 0)
            {

                while( op_idx > -1 )
                {
                    p_node = ops[op_idx-1];
                    p_pres = parser_node_get_op_presc( p_node->data.op );

                    // current node has greater prescedence
                    if( p_pres < c_pres )
                    {
                        break;
                    }

                    // Pop and append to postfix
                    dll_append(postfix, p_node );

                    // move to next idx
                    op_idx--;
                }
            }

            // Append the current operator
            dll_append(postfix, c_node );
        }
        else
        {
            dll_append(postfix, c_node );
        }
    }

    return 0;
}

static int dll_parser_node_cmp( void* a, void* b)
{
    return parser_node_cmp((parser_node_t*)a, (parser_node_t*)b) != true;
}

static bool dll_parser_node_match( void* a, void* b)
{
    return parser_node_cmp((parser_node_t*)a, (parser_node_t*)b);
}

static void dll_parser_node_release( void* a)
{
    parser_node_t* node = (parser_node_t*)a;

    if( node )
    {
        free(node);
    }
}

/**
 * @brief                 case PARSER_OP_T_PLUS:
                {
                    
                }
                break;

                case PARSER_OP_T_MINUS:
                {

                }
                break;

                case PARSER_OP_T_MUL:
                {

                }
                break;

                case PARSER_OP_T_DIV:
                {

                }
                break;

                case PARSER_OP_T_POW:
                {

                }
                break;

                case PARSER_OP_T_SQRT:
                {

                }
                break;

                case PARSER_OP_T_MAX:
                {

                }
                break;

                case PARSER_OP_T_MIN:
                {

                }
                break;
 * 
 */