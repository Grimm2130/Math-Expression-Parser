#include "dll.h"
#include "mexp_tree.h"
#include "token.h"
#include "lexer.h"
#include "parser.h"
#include "parser_node.h"
#include "parser_operator_type.h"
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include <math.h>

#define PARSER_STACK_INIT(parser_ptr)   \
    (parser_ptr)->idx = -1; 
    // memset((parser_ptr)->buf, 0, (sizeof(parser_node_t*) * PARSER_NODE_STACK_SIZE));

static int dll_parser_node_cmp( void* a, void* b);
static bool dll_parser_node_match( void* a, void* b);
static void dll_parser_node_release( void* a);

static parser_node_t* parser_exp_stack_top(parser_t*);
static parser_node_t* parser_exp_stack_pop(parser_t*);
static int parser_exp_stack_push(parser_t*, parser_node_t*);
static parser_node_t* parser_op_stack_top(parser_t*);
static parser_node_t* parser_op_stack_pop(parser_t*);
static int parser_op_stack_push(parser_t*, parser_node_t*);

static int parser_process_token_impl( parser_t* parser, lexer_t* lexer );
static int parser_generate_postfix_sequence(parser_t*);
static int parser_generate_expression_tree(parser_t*);
static int parser_validate(parser_t*);
static int parser_validate_parenthesis(parser_t*);


static parser_node_t* parser_exp_stack_top(parser_t* parser)
{
    if( parser->exp_stack.idx == -1 ) return NULL;
    return parser->exp_stack.buf[parser->exp_stack.idx];
}

static parser_node_t* parser_exp_stack_pop(parser_t* parser)
{
    if( parser->exp_stack.idx == -1 ) return NULL;
    return parser->exp_stack.buf[parser->exp_stack.idx--];
}

static int parser_exp_stack_push(parser_t* parser, parser_node_t* node)
{
    if( parser->exp_stack.idx == (PARSER_NODE_STACK_SIZE-1) ) return 1;
    parser->exp_stack.buf[++parser->exp_stack.idx] = node;
    return 0;
}

static parser_node_t* parser_op_stack_top(parser_t* parser)
{
    if( parser->op_stack.idx == -1 ) return NULL;
    return parser->op_stack.buf[parser->op_stack.idx];
}

static parser_node_t* parser_op_stack_pop(parser_t* parser)
{
    if( parser->op_stack.idx == -1 ) return NULL;
    return parser->op_stack.buf[parser->op_stack.idx--];
}

static int parser_op_stack_push(parser_t* parser, parser_node_t* node)
{   
    if( parser->op_stack.idx == (PARSER_NODE_STACK_SIZE-1) ) return 1;
    parser->op_stack.buf[++parser->op_stack.idx] = node;
    return 0;
}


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
    PARSER_STACK_INIT(&(parser->exp_stack));
    PARSER_STACK_INIT(&(parser->op_stack));
    parser->exp = NULL;
}


int parser_process_tokens( parser_t* parser, lexer_t* lexer )
{
    int res = 1;

    if( parser_process_token_impl(parser, lexer) == 0 )
    {
        if( parser_generate_postfix_sequence(parser) == 0 )
        {
            if( parser_generate_expression_tree(parser) == 0 )
            {
                if(parser_validate(parser) == 0)
                {
                    res = 0;
                }
            }
        }
    }

    return res;
}

// Compute the final result
const char * parser_eval( parser_t * parser)
{
    static char res_buf[100];
    
    parser_node_t* node;
    parser_node_t* res;
    parser_node_t* left;
    parser_node_t* right;
    
    dll_t* postfix = parser->nodes_postfix;

    dll_iterator_reset(postfix);

    while( (node = (parser_node_t*)dll_iterator_curr(postfix)) )
    {
        if( PARSER_NODE_IS_OP(node) )
        {
            res = NULL;

            if( PARSER_NODE_SINGLE_OPERAND(node) )
            {
                right = parser_exp_stack_pop(parser);
                res = parser_node_create_int("0", 1 );
            }
            else if(PARSER_NODE_DOUBLE_OPERAND(node))
            {
                right = parser_exp_stack_pop(parser);
                left = parser_exp_stack_pop(parser);
                res = parser_node_create_int("0", 1 );
            }

            switch(node->data.op)
            {
                case PARSER_OP_T_PLUS:
                {
                    res->data.val._int = left->data.val._int + right->data.val._int;
                }   
                break;
                case PARSER_OP_T_MINUS:
                {
                    res->data.val._int = left->data.val._int - right->data.val._int;
                }   
                break;
                case PARSER_OP_T_MUL:
                {
                    res->data.val._int = left->data.val._int * right->data.val._int;
                }   
                break;
                case PARSER_OP_T_DIV:
                {
                    res->data.val._int = left->data.val._int / right->data.val._int;
                }   
                break;
                case PARSER_OP_T_POW:
                {
                    res->data.val._int = (uint64_t)pow((double)left->data.val._int, (double)right->data.val._int);
                }   
                break;
                case PARSER_OP_T_MAX:
                {
                    res->data.val._int = left->data.val._int > right->data.val._int ? left->data.val._int : right->data.val._int;
                }   
                break;
                case PARSER_OP_T_MIN:
                {
                    res->data.val._int = left->data.val._int < right->data.val._int ? left->data.val._int : right->data.val._int;
                }   
                break;

                case PARSER_OP_T_SQRT:
                    res->data.val._int = sqrt((double)right->data.val._int);
                break;

                case PARSER_OP_T_ACOS:
                    res->data.val._int = acos((double)right->data.val._int);
                break;

                case PARSER_OP_T_NONE:
                default:
                {
                    res = NULL;
                }
                break;
            }

            if( res )
            {
                parser_exp_stack_push(parser, res);
            }
        }
        else
        {
            parser_exp_stack_push(parser, node);
        }

        dll_iterator_next(postfix);
    }

    if( res ) snprintf(res_buf, 100, "%lld", res->data.val._int );
    else snprintf(res_buf, 100, "<No result>");

    return res_buf;
}

void parser_release(parser_t * parser)
{
    // clear contents of Expression tree
    // Clear contents of postfix nodes
    // Clear infix nodes
}

static int parser_process_token_impl( parser_t* parser, lexer_t* lexer )
{
    parser_node_t * node;
    token_t * p_token = NULL;
    token_t * c_token;
    token_t * n_token;
    
    // reset the lexer
    lexer_token_stream_reset(lexer);
    
    while((c_token = lexer_token_stream_curr(lexer)))
    {
        node = NULL;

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
                }
            }
            break;
    
            case TOKEN_T_OP:
            {
                // Handle basic operators
                if(strncmp(c_token->val.str.buf, "+", c_token->val.str.len) == 0 )
                {
                    node = parser_node_create_op(PARSER_OP_T_PLUS);
                }

                else if(strncmp(c_token->val.str.buf, "-", c_token->val.str.len) == 0 )
                {
                    node = parser_node_create_op(PARSER_OP_T_MINUS);
                }

                else if(strncmp(c_token->val.str.buf, "*", c_token->val.str.len) == 0 )
                {
                    node = parser_node_create_op(PARSER_OP_T_MUL);
                }

                else if(strncmp(c_token->val.str.buf, "/", c_token->val.str.len) == 0 )
                {
                    node = parser_node_create_op(PARSER_OP_T_DIV);
                }

                else if(strncmp(c_token->val.str.buf, "^", c_token->val.str.len) == 0 )
                {
                    node = parser_node_create_op(PARSER_OP_T_POW);
                }

                else
                {
                    // unknown operator
                    assert(0);
                }
            }
            break;
    
            case TOKEN_T_ID:
            {

                // handle operators that are not single characters
                if( (strlen("max") == c_token->val.str.len) && strncmp(c_token->val.str.buf, "max", c_token->val.str.len) == 0 )
                {
                    node = parser_node_create_op(PARSER_OP_T_MAX);
                }
                else if((strlen("min") == c_token->val.str.len) && strncmp(c_token->val.str.buf, "min", c_token->val.str.len) == 0 )
                {
                    node = parser_node_create_op(PARSER_OP_T_MIN);
                }
                else if((strlen("sqrt") == c_token->val.str.len) && strncmp(c_token->val.str.buf, "sqrt", c_token->val.str.len) == 0 )
                {
                    node = parser_node_create_op(PARSER_OP_T_SQRT);
                }
                else if((strlen("acos") == c_token->val.str.len) && strncmp(c_token->val.str.buf, "acos", c_token->val.str.len) == 0 )
                {
                    node = parser_node_create_op(PARSER_OP_T_ACOS);
                }
                else
                {
                    // other identifiers
                }
            }
            break;
            
            case TOKEN_T_PARENTHESIS_OPEN:
            {
                node = parser_node_create_parenthesis_open();
            }
            break;
            
            case TOKEN_T_PARENTHESIS_CLOSE:
            {
                node = parser_node_create_parenthesis_close();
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

        if(node) dll_append( parser->nodes, node );

        // move to the next token
        lexer_token_stream_next(lexer);
    }
    
    return 0;
    
}

static int parser_generate_postfix_sequence(parser_t* parser)
{
    char c_pres, p_pres;
    parser_node_t *c_node;
    parser_node_t *p_node;

    // reset operand stack index
    dll_t *infix =  parser->nodes;
    dll_t *postfix =  parser->nodes_postfix;

    dll_iterator_reset( infix );

    while( (c_node = dll_iterator_curr( infix ) ) )
    {
        if(PARSER_NODE_IS_OP(c_node))
        {
            // get operator prescedence
            c_pres = parser_node_get_op_presc(c_node->data.op);

            // left associative
            if( parser_node_get_op_assoc(c_node->data.op) == 0)
            {
                // while can get element from the top of stack
                while( (p_node = parser_op_stack_top(parser)) )
                {
                    if( PARSER_NODE_IS_OP(p_node) )
                    {
                        p_pres = parser_node_get_op_presc( p_node->data.op );
    
                        // current node has greater prescedence
                        if( (p_pres < c_pres) )
                        {
                            break;
                        }
    
                        dll_append(postfix, p_node );
    
                        // move to next idx
                        parser_op_stack_pop(parser);
                        
                    }
                    else if( p_node->_class == PARSER_NODE_C_PARENTHESIS_OPEN )
                    {
                        break;
                    }
                    else
                    {
                        // ?
                    }
                }
            }
            
            parser_op_stack_push(parser, c_node);
        }
        else if( PARSER_NODE_IS_PARENTHESIS(c_node) )
        {
            if(c_node->_class == PARSER_NODE_C_PARENTHESIS_OPEN)
            {
                parser_op_stack_push(parser, c_node);
            }
            else
            {
                while( (p_node = parser_op_stack_top(parser)) && (p_node->_class != PARSER_NODE_C_PARENTHESIS_OPEN) )
                {
                    dll_append(postfix, p_node );
                    parser_op_stack_pop(parser);
                }
                
                // remove the last node
                assert( p_node && (p_node->_class ==  PARSER_NODE_C_PARENTHESIS_OPEN) );
                parser_op_stack_pop(parser);
            }
        }
        else
        {
            dll_append(postfix, c_node );
        }

        dll_iterator_next(infix);
    }

    // Append the operators
    while((p_node = parser_op_stack_top(parser)))
    {
        dll_append(postfix, p_node );
        parser_op_stack_pop(parser);
    }

    return 0;
}

static int parser_generate_expression_tree(parser_t* parser)
{
    static int op_idx;
    static mexp_tree_node_t* exp_nodes[100];



    return 0;
}

static int parser_validate_parenthesis(parser_t* parser)
{
    int x;
    parser_node_t * node;
    dll_iterator_reset( parser->nodes);

    while( (node = dll_iterator_curr(parser->nodes)) )
    {
        if(PARSER_NODE_IS_PARENTHESIS(node) )
        {
            if( node->_class == PARSER_NODE_C_PARENTHESIS_OPEN )
            {
                if( (x = parser_exp_stack_push(parser, node)) != 0 )
                {
                    // ! HANDLE ERROR
                    assert(false);
                }
            }
            else if( node->_class == PARSER_NODE_C_PARENTHESIS_CLOSE )
            {
                if( parser_exp_stack_pop(parser) == NULL )
                {
                    // ! HANDLE ERROR
                    assert(false);
                }
            }
        }

        dll_iterator_next(parser->nodes);
    }

    return (parser_exp_stack_pop(parser) != NULL);
}

static int parser_validate(parser_t* parser)
{
    int res = 1;

    if( parser_validate_parenthesis(parser) == 0 )
    {
        res = 0;
    }

    PARSER_STACK_INIT(&(parser->exp_stack));

    return res;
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


#if defined(DEBUG)

const char * parser_dump_nodes_infix(parser_t * parser)
{
    static char buf[1024];
    
    memset(buf, 0, 1024);
    
    int idx = 0;
    parser_node_t *node;
    dll_t* nodes = parser->nodes;
    
    dll_iterator_reset(nodes);
    
    while((node = (parser_node_t*)dll_iterator_curr(nodes)))
    {
        idx = strlen(buf);
        snprintf( buf + idx , 1024 - idx, "%s\n", parser_node_str(node));
        dll_iterator_next(nodes);
    }
    
    return buf;
}

const char * parser_dump_nodes_postfix(parser_t * parser)
{
    static char buf[1024];
    
    memset(buf, 0, 1024);
    int idx = 0;
    parser_node_t *node;
    dll_t* nodes = parser->nodes_postfix;
    
    dll_iterator_reset(nodes);
    
    while((node = (parser_node_t*)dll_iterator_curr(nodes)) && idx < 1024)
    {
        idx = strlen(buf);
        snprintf( buf + idx , 1024 - idx, "%s\n", parser_node_str(node));
        dll_iterator_next(nodes);
    }
    
    return buf;
}

#endif