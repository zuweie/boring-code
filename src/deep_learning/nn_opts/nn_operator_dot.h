#ifndef __NN_OPERATOR_DOT_H__
#define __NN_OPERATOR_DOT_H__

#include "deep_learning/compute_graph2/cg_operator.h"
#include "deep_learning/compute_graph2/cg_debug.h"

typedef struct nn_operand nn_operand_t;

typedef struct opt_dot
{
    cg_operator_t operator;
    nn_operand_t* x1;
    nn_operand_t* x2;
} opt_dot_t;

static inline int __opt_dot_calc(cg_operator_t* thiz, cg_operand_t* out)
{
    opt_dot_t* opt = (opt_dot_t*) thiz;
    CG_DEBUG("calculate@%s: %s = %s dot %s\n", CG_NODE_ID(thiz), CG_NODE_ID(out), CG_NODE_ID(opt->x1), CG_NODE_ID(opt->x2));
    return 0;
}

static inline int __opt_dot_diff(cg_operator_t* thiz, cg_operand_t* variant, cg_operand_t* in_gard)
{
    opt_dot_t* opt = (opt_dot_t*) thiz;
    CG_DEBUG("diff@%s: "\n, CG_NODE_ID(opt))
    return 0;
}
static inline opt_dot_t* opt_dot_create(const char* id, nn_operand_t* x1, nn_operand_t* x2)
{
    opt_dot_t* opt = (opt_dot_t*) malloc (sizeof(opt_dot_t));
    cg_operator_init(opt, id, __opt_dot_calc, __opt_dot_diff, NULL);
    opt->x1 = x1;
    opt->x2 = x2;
    return opt;
}


#endif