#if !defined(__MATH_EXPRESSION_TREE_H__)
#define __MATH_EXPRESSION_TREE_H__

#include <stdio.h>
#include <stdint.h>

// typedef enum 
// {
//     MEXP_C_OP,
//     MEXP_C_CONST,       // Constant (int, float, double)
//     MEXP_C_VAR,         // variable representing a constant or expression
// } mexp_tree_node_class;

// #define MEXP_VAR_LEN 50U

// typedef enum 
// {
//     MEXP_OP_PLUS,
//     MEXP_OP_MINUS,
//     MEXP_OP_MUL,
//     MEXP_OP_DIV,
//     MEXP_OP_POW,
//     MEXP_OP_SQRT,
//     MEXP_OP_MAX,
//     MEXP_OP_MIN,
//     MEXP_OP_NONE,
// } mexp_tree_operator_type;

typedef struct mexp_tree_node mexp_tree_node_t;

typedef struct mexp_tree_node
{
    void* data;    
    mexp_tree_node_t *left;
    mexp_tree_node_t *right;
} mexp_tree_node_t;


typedef struct mexp_tree
{
    size_t count;
    mexp_tree_node_t * root;
} mexp_tree_t;

#endif // __MATH_EXPRESSION_TREE_H__
