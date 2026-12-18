#include "parser_operator_type.h"


const char * parser_op_type_str(const parser_operator_type type)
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

char parser_node_get_op_presc( const parser_operator_type type )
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

char parser_node_get_op_assoc( const parser_operator_type type )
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
