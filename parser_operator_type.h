#if !defined(__PARSER_OP_TYPE_H__)
#define __PARSER_OP_TYPE_H__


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


const char * parser_op_type_str(const parser_operator_type type);
char parser_node_get_op_presc( const parser_operator_type type );
char parser_node_get_op_assoc( const parser_operator_type type );

#endif // __PARSER_OP_TYPE_H__
