#include "dll.h"
#include "mexp_tree.h"
#include "token.h"
#include "lexer.h"
#include "parser.h"
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include <math.h>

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
    PARSER_NODE_C_PARENTHESIS_OPEN,
    PARSER_NODE_C_PARENTHESIS_CLOSE,
} parser_node_class;

typedef enum 
{
    PARSER_OP_T_PLUS,
    PARSER_OP_T_MINUS,
    PARSER_OP_T_MUL,
    PARSER_OP_T_DIV,
    PARSER_OP_T_POW,
    PARSER_OP_T_MAX,
    PARSER_OP_T_MIN,
    PARSER_OP_T_SQRT,
    PARSER_OP_T_ACOS,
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
            int64_t _int;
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
#define PARSER_NODE_IS_PARENTHESIS(node_ptr)   (((node_ptr)->_class == PARSER_NODE_C_PARENTHESIS_OPEN) || ((node_ptr)->_class == PARSER_NODE_C_PARENTHESIS_CLOSE))

#define PARSER_NODE_SINGLE_OPERAND(node_ptr)    (   \
    (node_ptr)->data.op == PARSER_OP_T_SQRT ||  \
    (node_ptr)->data.op == PARSER_OP_T_ACOS  \
)

#define PARSER_NODE_DOUBLE_OPERAND(node_ptr)    (   \
    ((node_ptr)->data.op == PARSER_OP_T_PLUS) || \
    ((node_ptr)->data.op == PARSER_OP_T_MINUS)    || \
    ((node_ptr)->data.op == PARSER_OP_T_MUL)  || \
    ((node_ptr)->data.op == PARSER_OP_T_DIV)  || \
    ((node_ptr)->data.op == PARSER_OP_T_MIN)  || \
    ((node_ptr)->data.op == PARSER_OP_T_MAX)  || \
    ((node_ptr)->data.op == PARSER_OP_T_POW)    \
)

static parser_node_t* parser_node_create_op( const parser_operator_type type );
static parser_node_t* parser_node_create_int( const char* str, const size_t len );
static parser_node_t* parser_node_create_flt();
static parser_node_t* parser_node_create_dbl();
static parser_node_t* parser_node_create_var();
static parser_node_t* parser_node_create_parenthesis_open();
static parser_node_t* parser_node_create_parenthesis_close();
static void parser_node_init( parser_node_t* a );
static bool parser_node_cmp( parser_node_t* a, parser_node_t* b );
static void parser_node_release( parser_node_t* a );
static const char* parser_node_str(const parser_node_t* node );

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
    int64_t val = 0;
    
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

static parser_node_t* parser_node_create_parenthesis_open()
{
    parser_node_t *node = calloc(1, PARSER_NODE_SIZE );
    node->_class = PARSER_NODE_C_PARENTHESIS_OPEN;
    node->data.val._int = 0;
    return node;
}

static parser_node_t* parser_node_create_parenthesis_close()
{
    parser_node_t *node = calloc(1, PARSER_NODE_SIZE );
    node->_class = PARSER_NODE_C_PARENTHESIS_CLOSE;
    node->data.val._int = 1;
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

static const char * parser_node_class_str(const parser_node_class _cls)
{
    switch(_cls)
    {
        case PARSER_NODE_C_OP: return "operator";
        case PARSER_NODE_C_INT: return "int";
        case PARSER_NODE_C_FLT: return "float";
        case PARSER_NODE_C_DBL: return "double";
        case PARSER_NODE_C_VAR: return "variable";
        case PARSER_NODE_C_PARENTHESIS_OPEN: return "parenthesis - (";
        case PARSER_NODE_C_PARENTHESIS_CLOSE: return "parenthesis - )";
        default: return "";
    }
}

static const char * parser_op_type_str(const parser_operator_type type)
{
    switch(type)
    {
        case PARSER_OP_T_PLUS: return "+";
        case PARSER_OP_T_MINUS: return "-";
        case PARSER_OP_T_MUL: return "*";
        case PARSER_OP_T_DIV: return "/";
        case PARSER_OP_T_POW: return "^";
        case PARSER_OP_T_MAX: return "max";
        case PARSER_OP_T_MIN: return "min";
        case PARSER_OP_T_SQRT: return "sqrt";
        case PARSER_OP_T_ACOS: return "acos";
        case PARSER_OP_T_NONE: 
        default:
            return "<none>";
    }
}

static const char* parser_node_str(const parser_node_t* node )
{
    #define BUF_LEN 100
    static char buf[BUF_LEN];

    memset(buf, 0, BUF_LEN);

    switch(node->_class)
    {
        case PARSER_NODE_C_OP:
        {
            switch(node->data.op)
            {
                case PARSER_OP_T_PLUS:
                {
                    snprintf(buf, BUF_LEN, "{operator - '+'}");
                }
                break;
                
                case PARSER_OP_T_MINUS:
                {
                    snprintf(buf, BUF_LEN, "{operator - '-'}");
                }
                break;
                
                case PARSER_OP_T_MUL:
                {
                    snprintf(buf, BUF_LEN, "{operator - '*'}");
                }
                break;
                
                case PARSER_OP_T_DIV:
                {
                    snprintf(buf, BUF_LEN, "{operator - '/'}");
                }
                break;

                case PARSER_OP_T_POW:
                {
                    snprintf(buf, BUF_LEN, "{operator - 'pow'}");
                }
                break;
                
                case PARSER_OP_T_SQRT:
                {
                    snprintf(buf, BUF_LEN, "{operator - 'sqrt'}");
                }
                break;
                
                case PARSER_OP_T_ACOS:
                {
                    snprintf(buf, BUF_LEN, "{operator - 'acos'}");
                }
                break;
                
                case PARSER_OP_T_MAX:
                {
                    snprintf(buf, BUF_LEN, "{operator - 'max'}");
                }
                break;
                
                case PARSER_OP_T_MIN:
                {
                    snprintf(buf, BUF_LEN, "{operator - 'min'}");
                }
                break;
                
                case PARSER_OP_T_NONE:
                default:
                {
                    snprintf(buf, BUF_LEN, "{operator - '<none>'}");
                }
                break;
            }
        }
        break;

        case PARSER_NODE_C_INT:
        {
            snprintf(buf, BUF_LEN, "{Int - '%lld'}", node->data.val._int );
        }
        break;

        case PARSER_NODE_C_FLT:
        {
            snprintf(buf, BUF_LEN, "{Float - '%f'}", node->data.val._flt );
        }
        break;

        case PARSER_NODE_C_DBL:
        {
            snprintf(buf, BUF_LEN, "{Double - '%lf'}", node->data.val._dbl );
        }
        break;

        case PARSER_NODE_C_VAR:
        {
            snprintf(buf, BUF_LEN, "{Variable - ('%s' @ %p)}", node->data.val.var.name, node->data.val.var.data );
        }
        break;
                
        case PARSER_NODE_C_PARENTHESIS_OPEN:
        {
            snprintf(buf, BUF_LEN, "{operator - '('}");
        }
        break;
        
        case PARSER_NODE_C_PARENTHESIS_CLOSE:
        {
            snprintf(buf, BUF_LEN, "{operator - ')'}");
        }
        break;


        default:
        break;
    }

    return buf;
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
            
        case PARSER_OP_T_MAX:
        case PARSER_OP_T_MIN:
        case PARSER_OP_T_POW:
        case PARSER_OP_T_SQRT:
        case PARSER_OP_T_ACOS:
            return 4;

        case PARSER_OP_T_NONE:
        default:
            return 0;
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

        case PARSER_OP_T_MAX:
        case PARSER_OP_T_MIN:
        case PARSER_OP_T_POW:
        case PARSER_OP_T_SQRT:
        case PARSER_OP_T_ACOS:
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

static int parser_process_token_impl( parser_t* parser, lexer_t* lexer );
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
    parser->exp = NULL;
}


int parser_process_tokens( parser_t* parser, lexer_t* lexer )
{
    int res = parser_process_token_impl(parser, lexer);

    if( res == 0 )
    {
        res = parser_generate_postfix_sequence(parser);

        if( res == 0 )
        {
            res = parser_generate_expression_tree(parser);

            if( res == 0 )
            {
                res = parser_validate(parser);
            }
        }
    }

    return res;
}

// Compute the final result
const char * parser_eval( parser_t * parser)
{
    static char res_buf[100];
    static int idx;
    static parser_node_t* vars[100];
    
    parser_node_t* node;
    parser_node_t* res;
    parser_node_t* left;
    parser_node_t* right;
    
    idx = -1;
    dll_t* postfix = parser->nodes_postfix;

    dll_iterator_reset(postfix);

    while( (node = (parser_node_t*)dll_iterator_curr(postfix)) )
    {
        if( PARSER_NODE_IS_OP(node) )
        {
            res = NULL;

            if( PARSER_NODE_SINGLE_OPERAND(node) )
            {
                right = vars[idx--];
                res = parser_node_create_int("0", 1 );
            }
            else if(PARSER_NODE_DOUBLE_OPERAND(node))
            {
                right = vars[idx--];
                left = vars[idx--];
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
                    
                }
                break;
            }

            if( res )
            {
                vars[++idx] = res;
            }
        }
        else
        {
            vars[++idx] = node;
        }

        dll_iterator_next(postfix);
    }

    assert( idx == 0 );

    snprintf(res_buf, 100, "%lld", res->data.val._int );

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
    static int op_idx;
    static parser_node_t* ops[100];

    char c_pres, p_pres;
    parser_node_t *c_node;
    parser_node_t *p_node;

    // reset operand stack index
    op_idx = -1;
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
                while( op_idx > -1 )
                {
                    // get current operator at the top of stack
                    p_node = ops[op_idx];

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
                        op_idx--;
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

            ops[++op_idx] = c_node;
        }
        else if( PARSER_NODE_IS_PARENTHESIS(c_node) )
        {
            if(c_node->_class == PARSER_NODE_C_PARENTHESIS_OPEN)
            {
                ops[++op_idx] = c_node;
            }
            else
            {
                while( (op_idx > -1) && (ops[op_idx]->_class != PARSER_NODE_C_PARENTHESIS_OPEN) )
                {
                    dll_append(postfix, ops[op_idx--] );
                }

                assert( ops[op_idx]->_class ==  PARSER_NODE_C_PARENTHESIS_OPEN );
                op_idx--;
            }
        }
        else
        {
            dll_append(postfix, c_node );
        }

        dll_iterator_next(infix);
    }

    while(op_idx > -1)
    {
        dll_append(postfix, ops[op_idx--] );
    }

    return 0;
}

static int parser_generate_expression_tree(parser_t* parser)
{
    static int op_idx;
    static mexp_tree_node_t* exp_nodes[100];



    return 0;
}

static int parser_validate(parser_t* parser)
{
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