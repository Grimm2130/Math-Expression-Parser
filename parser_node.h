#if !defined(__PARSER_NODE_H__)
#define __PARSER_NODE_H__

#include "parser_operator_type.h"
#include "stdbool.h"
#include "stdint.h"
#include "stdio.h"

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


parser_node_t* parser_node_create_op( const parser_operator_type type );
parser_node_t* parser_node_create_int( const char* str, const size_t len );
parser_node_t* parser_node_create_flt();
parser_node_t* parser_node_create_dbl();
parser_node_t* parser_node_create_var();
parser_node_t* parser_node_create_parenthesis_open();
parser_node_t* parser_node_create_parenthesis_close();
void parser_node_init( parser_node_t* a );
bool parser_node_cmp( parser_node_t* a, parser_node_t* b );
void parser_node_release( parser_node_t* a );
const char* parser_node_str(const parser_node_t* node );

/*
*	================================== MACROS ==================================
*/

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

#endif // __PARSER_NODE_H__
