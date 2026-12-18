#include "parser_node.h"
#include "stdlib.h"
#include "string.h"


parser_node_t* parser_node_create_op( const parser_operator_type type )
{
    parser_node_t *node = calloc(1, PARSER_NODE_SIZE );
    node->_class = PARSER_NODE_C_OP;
    node->data.op = type;
    return node;
}

parser_node_t* parser_node_create_int( const char* str, const size_t len )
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

parser_node_t* parser_node_create_parenthesis_open()
{
    parser_node_t *node = calloc(1, PARSER_NODE_SIZE );
    node->_class = PARSER_NODE_C_PARENTHESIS_OPEN;
    node->data.val._int = 0;
    return node;
}

parser_node_t* parser_node_create_parenthesis_close()
{
    parser_node_t *node = calloc(1, PARSER_NODE_SIZE );
    node->_class = PARSER_NODE_C_PARENTHESIS_CLOSE;
    node->data.val._int = 1;
    return node;
}


parser_node_t* parser_node_create_flt()
{
    return NULL;
    
}

parser_node_t* parser_node_create_dbl()
{
    return NULL;
}

parser_node_t* parser_node_create_var()
{
    return NULL;
}


bool parser_node_cmp( parser_node_t* a, parser_node_t* b )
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

const char * parser_node_class_str(const parser_node_class _cls)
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


const char* parser_node_str(const parser_node_t* node )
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
